# SQL.md

Design document for a hypothetical modern FileMaker SQL plugin that closes all gaps left by existing solutions and adds capabilities FileMaker has never had.

---

## Origin & Motivation

Sparked by analysis of the BaseElements Plugin (`BE_FileMakerSQL`) and its limitations:

- FileMaker's native `ExecuteSQL()` is SELECT-only
- `BE_FileMakerSQL` uses the privileged SDK APIs (`ExprEnv::ExecuteFileSQL` / `ExecuteFileSQLTextResult`) which support DDL+DML (see below), but:
  - No parameterized query support (the `parameters` DataVect is always passed empty)
  - No JSON output
  - No container field INSERT via SQL (binary bind params not exposed)
  - Awkward legacy separator-based output format

**SQL command categories:**
- **DDL** (Data Definition Language) — commands that modify the database *structure*: `CREATE TABLE`, `ALTER TABLE`, `DROP TABLE`, `CREATE INDEX`, etc.
- **DML** (Data Manipulation Language) — commands that modify *data* inside tables: `INSERT`, `UPDATE`, `DELETE`
- **SELECT** — reads data, technically DQL (Data Query Language), often grouped with DML

FileMaker's native `ExecuteSQL()` only supports SELECT. The plugin SDK APIs unlock DDL+DML — the ability to reshape the schema and write/modify records entirely through SQL.

---

## Core Function Set

```
-- QUERY
SQL_Query ( sqlStatement ; { databaseName ; param1 ; param2 ; ... } )
-- SELECT → JSON array of objects, parameterized, variadic bind params

SQL_QueryPage ( sql ; pageSize ; offset ; { databaseName ; params... } )
-- Paginated SELECT using OFFSET/FETCH FIRST → {"data":[...],"offset":N,"has_more":true}

SQL_QueryRaw ( sqlStatement ; columnSeparator ; rowSeparator ; { databaseName } )
-- Legacy tab/return delimited output for backward compatibility

SQL_QueryCached ( sql ; ttlSeconds ; { databaseName ; params... } )
-- SELECT with in-memory LRU cache, auto-invalidated on schema change or file close

SQL_QueryTimed ( sql ; { databaseName ; params... } )
-- SELECT with microsecond execution timing → {"data":[...],"execution_us":N,"rows":N}

-- WRITE
SQL_Execute ( sqlStatement ; { databaseName ; param1 ; param2 ; ... } )
-- DDL/DML with no result: CREATE, ALTER, DROP, TRUNCATE, INSERT, UPDATE, DELETE

SQL_Batch ( jsonStatements ; { databaseName ; stopOnError } )
-- Execute JSON array of SQL statements sequentially → per-statement results and errors

SQL_Import ( data ; tableName ; format ; { optionsJson } )
-- Bulk insert CSV/JSON/NDJSON → {"inserted":N,"updated":N,"failed":N,"errors":[]}

-- DDL STATUS
SQL_DDLStatus ()
-- Returns status/error of last deferred DDL command (DDL is always async)

-- CONTAINER
SQL_QueryContainer ( sql ; format ; { databaseName ; params... } )
-- Returns FIRST container value from result set as kDTBinary
-- Auto-appends FETCH FIRST ROW ONLY if not present (FM syntax, not LIMIT)
-- format: "JPEG" | "PNG" | "PDF" | "FILE" | "DEFAULT" (uses SQL GetAs() extension)

-- SCHEMA
SQL_Tables ( { databaseName } )
-- SELECT from FileMaker_Tables → JSON array of table metadata

SQL_Columns ( tableName ; { databaseName } )
-- SELECT from FileMaker_Fields → JSON array of field metadata

-- CACHE MANAGEMENT
SQL_CacheInvalidate ( { pattern } )
SQL_CacheStats () → {"entries":N,"hits":N,"misses":N,"size_bytes":N}

-- REACTIVE QUERIES
SQL_Watch ( watchId ; sql ; scriptName ; { intervalSeconds ; databaseName } )
SQL_Unwatch ( watchId )
SQL_WatchList () → JSON

-- GIS
SQL_GeoWithin ( wktGeometry ; wktBoundary )
SQL_GeoDistance ( wktPoint1 ; wktPoint2 ; unit )
SQL_GeoIntersects ( wktA ; wktB )

-- PROFILING
SQL_LastProfile () → {"execution_us":N,"rows":N,"sql":"...","cached":false}

-- ANALYSIS
SQL_Analyze ( sql ; { databaseName } )
-- Pseudo-EXPLAIN: table metadata, row estimates, index usage hints
-- → {"tables":[...],"row_estimates":{...},"uses_rowid":false,"notes":[...]}

-- CONFIGURATION
SQL_CacheConfig ( { maxBytesPerSession ; defaultTTLSeconds } )
-- Configure memory-bounded LRU cache limits per session

-- UTILITY
SQL_Version ()
-- → {"version":"1.0.0","build":"2026-04-06","fm_version":"22.0","api_version":76,
--    "features":["json","params","ddl","cache","gis"],"min_api":54}
```

---

## Feature Pillars

### 1. JSON-First Responses
- Uses `ExprEnv::ExecuteFileSQL` (RowVect path) instead of the text path
- Iterates rows and columns to build structured JSON
- Type-aware mapping:
  - Numbers → JSON numbers
  - Text → JSON strings
  - Nulls → `null`
  - Dates/Timestamps → ISO-8601 strings
- **Limitation:** `RowVect` has no column name API — keys must be derived by one of:
  1. Parsing column names from the SELECT clause in C++ (complex, fragile for `SELECT *` or aliases)
  2. Caller passes explicit column names as an extra argument
  3. Fall back to positional keys: `{"col1": ..., "col2": ...}`
- Optional metadata envelope:
  ```json
  {
    "data": [...],
    "count": 2,
    "columns": ["name", "age"]
  }
  ```

### 1b. Column Name Resolution via `FileMaker_Fields`

The `RowVect` API has no column name metadata (see Open Questions). Rather than fragile SQL string parsing, the recommended strategy is to **query `FileMaker_Fields`** at first use of a table and cache the result:

```sql
SELECT FieldName, FieldType, FieldClass FROM FileMaker_Fields WHERE TableName = 'Contacts'
```

This returns all field names and types for the table. The plugin caches this metadata (keyed by `tableName + databaseName`) and uses it to generate JSON keys.

**Resolution strategy (in priority order):**
1. **Single-table SELECT without aliases** — match column positions to `FileMaker_Fields` order. Reliable for `SELECT *` and `SELECT col1, col2`.
2. **Caller-supplied column names** — optional extra argument: `SQL_Query(sql ; db ; param1 ; ... ; { columnNamesJSON })`. Overrides all automatic resolution.
3. **Positional fallback** — `{"col1": ..., "col2": ...}` when the above methods can't resolve names (JOINs, subqueries, expressions).

**Cache invalidation:** On `kFMXT_SchemaChange` (Server, FM 21.1+) or by polling `FileMaker_Tables.ModCount` on idle (desktop). See Smart Cache Invalidation below.

### 2. Parameterized Queries Everywhere
- Bind values mapped positionally to `?` placeholders in the SQL string
- Mixed types supported in a single query (text + number + container)
- Eliminates SQL injection at the API level
- Implementation: pull args from the incoming plugin function `DataVect`, push into the `parameters` DataVect before calling `ExecuteFileSQL`

### 3. Container / Binary Handling
- **INSERT/UPDATE**: bind container field data via parameterized queries
- **SELECT → base64**: container columns encoded as base64 strings inside JSON
- **SELECT → disk**: write container binary directly to a file path
- **SELECT → container result**: return raw binary as FileMaker container value

### 4. GIS / Spatial Features
- FileMaker has zero native GIS support — this would be genuinely unique
- Storage strategy: WKT (Well-Known Text) stored in regular FileMaker text fields
- All spatial math done in C++ using the [GEOS library](https://libgeos.org/) (no external DB needed)
- Proposed functions:
  ```
  SQL_GeoWithin ( wktGeometry ; wktBoundary )
  SQL_GeoDistance ( wktPoint1 ; wktPoint2 ; unit )
  SQL_GeoIntersects ( wktA ; wktB )
  ```

### 5. DDL with Proper Async Handling
- Improves on BaseElements' single-global deferral pattern
- Queue multiple DDL commands, execute sequentially on idle callback
- `SQL_DDLStatus()` lets the caller poll for completion and errors
- Uses `FMX_SetToCurrentEnv` on idle tick (same mechanism as BaseElements, but with a proper queue)

**Per-session DDL queuing:** On FileMaker Server (`kFMXT_SASE`), multiple client sessions run concurrently on different threads. BaseElements uses a single global `g_ddl_command` — one user's DDL command overwrites another's. The fix is to key the queue by `ExprEnv::SessionID()`:

```cpp
// Per-session DDL queue — safe for concurrent Server sessions
std::map<ptrtype, std::queue<DDLCommand>> g_ddl_queues;
std::mutex g_ddl_mutex;

// On SQL_Execute(): queue DDL scoped to session
ptrtype sessionId = environment.SessionID();
{
    std::lock_guard<std::mutex> lock(g_ddl_mutex);
    g_ddl_queues[sessionId].push({ command });
}

// On kFMXT_Idle: drain ONLY the current session's queue
case kFMXT_Idle:
{
    ptrtype sessionId = plugin_call->parm2;  // parm2 = Session ID on idle
    std::lock_guard<std::mutex> lock(g_ddl_mutex);
    auto it = g_ddl_queues.find(sessionId);
    if (it != g_ddl_queues.end()) {
        while (!it->second.empty()) {
            ExprEnvUniquePtr env;
            FMX_SetToCurrentEnv(&(*env));
            it->second.front().execute(*env);
            it->second.pop();
        }
    }
    break;
}

// On kFMXT_SessionShutdown: cleanup
case kFMXT_SessionShutdown:
{
    ptrtype sessionId = plugin_call->parm2;
    std::lock_guard<std::mutex> lock(g_ddl_mutex);
    g_ddl_queues.erase(sessionId);
    break;
}
```

On FileMaker Pro desktop there is only one session, so the map has one entry — no overhead, identical code path.

**Script step alternative for DDL:** Since DDL is async (deferred to idle), it's awkward as a calculation function — the caller must poll `SQL_DDLStatus()` in a loop. A better approach for DDL is to register a **script step** via `ExprEnv::RegisterScriptStep()` (FM 16+, API 57). Script steps run in a script context where Pause/Resume is natural:

```
// FileMaker script — with script step (no polling loop needed):
SQL Execute DDL [ "CREATE TABLE Foo (id INT, name VARCHAR)" ]
// Script automatically pauses until DDL completes on idle, then resumes

// vs. calculation function approach (requires polling):
Set Variable [ $r ; SQL_Execute("CREATE TABLE Foo (id INT, name VARCHAR)") ]
Loop
  Set Variable [ $status ; SQL_DDLStatus() ]
  Exit Loop If [ JSONGetElement($status; "done") = 1 ]
  Pause/Resume Script [ Duration: 0.5 ]
End Loop
```

Both approaches should be offered: `SQL_Execute()` for DML (immediate, no deferral), and optionally a registered script step for DDL (deferred with auto-wait).

### 6. Transactions — NOT POSSIBLE via plugin SQL
- **Finding:** The SDK `ExprEnv` exposes no `BeginTransaction`, `Commit`, or `Rollback` methods
- The only transaction-related SDK constants are read-only `Get()` values: `kGet_TransactionState` and `kGet_RevertTransactionOnErrorState` — you can *query* transaction state but not *control* it
- FileMaker has an internal transaction system (used by native script steps `Start Transaction` / `Commit Transaction`) but it is not exposed to plugins via SQL
- **Conclusion:** Each SQL statement executed via `ExprEnv` is auto-committed. `SQL_Begin()` / `SQL_Commit()` / `SQL_Rollback()` are not implementable.

### 7. Multi-Database Joins — PARTIALLY SUPPORTED
- BaseElements allows targeting one open file at a time via `databaseName`
- FileMaker's SQL Reference documents `BaseFileName` in `FileMaker_Tables` — tables from other open files are visible
- The `databaseName` parameter in `ExecuteFileSQL` targets a specific open file
- Cross-file JOINs within a single SQL statement are not documented as supported — each statement targets one file
- **Practical approach:** run two `SQL_Query` calls against different files, join in C++ or return both result sets for the caller to merge

### 8. Reactive Queries — Push Notifications via Polling

Reactive queries let a FileMaker developer register a SQL query that the plugin re-executes periodically on idle. If the result changes, the plugin automatically triggers a FileMaker script via `FMX_StartScript`.

**Use case:** A dashboard shows a count of open orders. Instead of writing a looping script:

```
SQL_Watch ( "order_count" ; "SELECT COUNT(*) FROM Orders WHERE Status = 'open'" ; "RefreshDashboard" ; 5 )
```

Every ~5 seconds (on idle), the plugin re-runs the query. If the result differs from last time, it calls `FMX_StartScript("", "RefreshDashboard", kFMXT_Resume, resultData)`.

**Change detection:** Uses `ROWMODID` — every FM record has a modification counter. The plugin tracks `SELECT ROWID, ROWMODID FROM table` across idle ticks. If any `ROWMODID` changed, the watched data changed.

**Idle granularity caveat:** On desktop, `kFMXT_Idle` with `kFMXT_UserIdle` only fires after the user hasn't interacted for ~30 seconds. During active use, idle fires with `kFMXT_UserNotIdle` or `kFMXT_ScriptRunning`, which is more frequent but still not predictable. So `intervalSeconds = 5` doesn't mean exactly 5-second polling — it means "at least 5 seconds, whenever idle fires next." On Server (`kFMXT_SASE`), idle fires more regularly, so the interval is more accurate.

**Practical impact:** On desktop, reactive queries are "eventually consistent" — they detect changes within 30-60 seconds typically, not in real-time. On Server, sub-10-second detection is achievable.

---

## Capability Matrix

| Feature | Native FM | BaseElements | Super SQL Plugin |
|---|---|---|---|
| SELECT | ✅ | ✅ | ✅ |
| DDL / DML / TRUNCATE | ❌ | ✅ | ✅ |
| JSON output | ❌ | ❌ | ✅ |
| Parameterized queries | ✅ | ❌ | ✅ |
| Container INSERT via SQL (`PutAs`) | ❌ | ❌ | ✅ |
| Container SELECT by format (`GetAs`) | ❌ | partial | ✅ |
| Pagination (`OFFSET`/`FETCH FIRST`) | ❌ | ❌ | ✅ |
| Batch execution | ❌ | ❌ | ✅ |
| Bulk import (CSV/JSON/NDJSON) | ❌ | ❌ | ✅ |
| Query cache (LRU + TTL) | ❌ | ❌ | ✅ |
| Execution time profiling | ❌ | ❌ | ✅ (microseconds) |
| Schema introspection (JSON) | ❌ | ❌ | ✅ |
| Reactive queries / script triggers | ❌ | ❌ | ✅ |
| Structured error reporting | ❌ | ❌ | ✅ (`Get(LastExternalErrorDetail)`) |
| Query analysis (pseudo-EXPLAIN) | ❌ | ❌ | ✅ |
| Per-session state (Server-safe) | n/a | ❌ (single global) | ✅ |
| Plugin version / feature detection | ❌ | ❌ | ✅ |
| Memory-bounded cache | ❌ | ❌ | ✅ (LRU + byte limit) |
| Cryptographic utilities | ✅ native | ✅ (plugin) | ❌ redundant — use native FM |
| GIS / Spatial | ❌ | ❌ | ✅ (future dedicated plugin) |
| Transactions | ❌ | ❌ | ❌ (not possible) |
| Multi-DB joins (single statement) | ❌ | ❌ | ❌ (not supported by FM SQL) |
| Window functions / CTEs | ❌ | ❌ | ❌ (FM SQL-92 only) |

---

## Implementation Notes

### JSON Library
- `nlohmann/json` — header-only, easy to integrate, widely used in C++ projects
- Alternative: a lighter hand-rolled serializer to avoid dependency

### BinaryData Stream Types
`BinaryData` is a collection of typed streams (QuadChar key + raw bytes). Relevant stream types for container handling:
- `"FILE"` — raw binary file data
- `"ZLIB"` — zlib/gzip compressed file data
- `"JPEG"`, `"PNGf"`, `"GIFf"` — image formats (must include `"SIZE"` stream for display)
- `"FNAM"` — filename (use `GetFNAMData` / `AddFNAMData`)
- `"SIZE"` — image dimensions (use `GetSIZEData` / `AddSIZEData`)

For large blobs, use the streaming API to avoid full in-memory loading:
```cpp
uint32 context;
binaryData.AddBegin(dataType, &context);
binaryData.AddAppend(context, chunkSize, buffer); // repeat
binaryData.AddFinish(context);
```

### GIS Library
- [GEOS](https://libgeos.org/) — C++ port of JTS, covers all standard spatial predicates and operations
- Geometry stored as WKT in FileMaker text fields; parsed/evaluated entirely in plugin C++ code

### DDL Deferral Pattern (improved over BaseElements)
```cpp
// On function call: detect DDL, defer — must be mutex-protected
{
    std::lock_guard<std::mutex> lock(g_ddl_mutex);
    if (is_ddl_command()) {
        g_ddl_queue.push({ command, session_id });
        return kNoError;
    }
}

// On idle callback: drain queue — gFMX_ExternCallPtr access must be serialized
// parm2 of kFMXT_Idle = Session ID — scope DDL to correct session
{
    std::lock_guard<std::mutex> lock(g_ddl_mutex);
    while (!g_ddl_queue.empty()) {
        ExprEnvUniquePtr env;
        FMX_SetToCurrentEnv(&(*env));  // reads gFMX_ExternCallPtr — must be inside lock
        g_ddl_queue.front().execute(*env);
        g_ddl_queue.pop();
    }
}
```
**Warning:** BaseElements uses a single global without a mutex — safe on FileMaker Pro (single session), unsafe on Server (`kFMXT_SASE`) with concurrent sessions.

**Note:** BaseElements DDL detection only checks `ALTER`, `CREATE`, `DROP`. Super SQL must also defer `TRUNCATE TABLE` (documented in SQL Reference as a DDL-class operation that deletes all rows without a WHERE clause).

### Error Reporting via `kPluginErrResult`

FileMaker 16+ (API 57) introduced error result constants `kPluginErrResult1` through `kPluginErrResult8` (constants 1552-1559). When a plugin function returns one of these error codes, FileMaker populates `Get(LastExternalErrorDetail)` with the text content of the `result` parameter. This enables rich, structured error reporting.

**Pattern:** All `SQL_*` functions should use this mechanism on failure:

```cpp
if (error != kNoError) {
    // Build JSON error detail
    std::string detail = "{\"error\":" + std::to_string(error) +
        ",\"sql\":\"" + escaped_sql +
        "\",\"message\":\"" + error_message + "\"}";

    // Set result text — FM reads this for Get(LastExternalErrorDetail)
    TextUniquePtr errText;
    errText->Assign(detail.c_str());
    LocaleUniquePtr locale;
    results.SetAsText(*errText, *locale);
    return ExprEnv::kPluginErrResult1;  // 1552
}
```

**FileMaker script usage:**
```
Set Variable [ $result ; SQL_Query("SELECT * FROM BadTable") ]
If [ Get(LastError) = 1552 ]
  Set Variable [ $detail ; Get(LastExternalErrorDetail) ]
  // $detail = {"error":8309,"sql":"SELECT * FROM BadTable","message":"Table not found"}
End If
```

This replaces opaque numeric error codes with actionable JSON diagnostics.

### Per-Session State Scoping

On FileMaker Server (`kFMXT_SASE`), multiple client sessions run concurrently on different threads. Each session has a unique `SessionID()` (from `ExprEnv::SessionID()`). All mutable plugin state must be keyed by session to prevent cross-session contamination:

```cpp
// All mutable globals become per-session maps:
std::map<ptrtype, std::queue<DDLCommand>> g_ddl_queues;     // one DDL queue per session
std::map<ptrtype, LRUCache>               g_caches;         // one query cache per session
std::map<ptrtype, WatchMap>               g_watches;        // one watch list per session
std::map<ptrtype, ProfileData>            g_last_profiles;  // one last-profile per session
std::mutex g_session_mutex;  // protects all maps

// Every plugin function extracts the session key:
ptrtype sessionId = environment.SessionID();

// Cleanup on session shutdown:
case kFMXT_SessionShutdown:
{
    ptrtype sessionId = plugin_call->parm2;
    std::lock_guard<std::mutex> lock(g_session_mutex);
    g_ddl_queues.erase(sessionId);
    g_caches.erase(sessionId);
    g_watches.erase(sessionId);
    g_last_profiles.erase(sessionId);
    break;
}
```

On FileMaker Pro desktop there is only one session — the map has one entry. No overhead, identical code path. This pattern is mandatory for Server safety.

### Feature Detection at Init via `extnVersion`

The plugin uses features from different FM versions. At init, read the host's API version and gate features accordingly:

```cpp
static int g_api_version = 0;
static FMX_Application g_app_type = kFMXT_Pro;

case kFMXT_Init:
    g_api_version = plugin_call->extnVersion;  // e.g. 76 for FM 22
    g_app_type = static_cast<FMX_Application>(plugin_call->parm1);

    // Always register core functions
    registerCoreFunctions();  // SQL_Query, SQL_Execute, etc.

    if (g_api_version >= 57) {  // FM 16+
        registerScriptSteps();       // DDL script step
        // kPluginErrResult available — enable structured errors
    }
    if (g_api_version >= 60) {  // FM 18+
        registerGetFunctions();      // EvaluateGetFunction available
    }
    if (g_api_version >= 68) {  // FM 19.6+
        registerTimingFunctions();   // SQL_QueryTimed, SQL_LastProfile
        // kGet_CurrentTimeUTCMicroseconds available
    }
    if (g_api_version >= 75) {  // FM 21.1+
        // kFMXT_SchemaChange callback available
        g_schema_change_available = true;
    }
    break;
```

`SQL_Version()` reports which features are active for the current host, so callers can adapt.

### Smart Cache Invalidation

**On Server (FM 21.1+):** `kFMXT_SchemaChange` fires with a JSON payload (`parm2 = char*`, `parm3 = length`) describing the change. Parse this JSON to identify the affected table and only invalidate cache entries referencing that table — not the entire cache:

```cpp
case kFMXT_SchemaChange:
{
    const char* json = reinterpret_cast<const char*>(plugin_call->parm2);
    size_t len = static_cast<size_t>(plugin_call->parm3);
    std::string payload(json, len);

    // Parse JSON to extract affected table
    auto tableName = extractTableName(payload);

    std::lock_guard<std::mutex> lock(g_session_mutex);
    for (auto& [sessionId, cache] : g_caches) {
        cache.invalidateByTable(tableName);
    }
    // Also invalidate field-name metadata cache for this table
    g_field_cache.erase(tableName);
    break;
}
```

**Caveat:** The `kFMXT_SchemaChange` JSON schema is not publicly documented in the SDK headers. Test on actual FM 21.1+ Server to determine the format. Fall back to full cache invalidation if parsing fails.

**On Desktop (all versions):** `kFMXT_SchemaChange` never fires on desktop (`FMXExtern.h:265`: "This message only sent to plug-ins loaded in the server side scripting process"). Fallback strategy: on idle ticks, periodically query `SELECT TableName, ModCount FROM FileMaker_Tables` and compare against a cached snapshot. If any `ModCount` changed, invalidate cache entries for that table. Cost: one lightweight SELECT per poll interval (~30 seconds).

### Memory-Bounded Cache

Without a size limit, the query cache (`SQL_QueryCached`) can consume unbounded memory — especially on Server with many concurrent sessions caching large result sets.

**Solution:** LRU cache with a byte budget per session:

```cpp
class LRUCache {
    size_t maxBytes = 10 * 1024 * 1024;  // default 10MB per session
    size_t currentBytes = 0;
    std::list<CacheEntry> entries;        // ordered by access time (MRU at front)
    std::unordered_map<std::string, std::list<CacheEntry>::iterator> index;

    void put(const std::string& key, const std::string& resultJson, time_t ttl) {
        size_t entrySize = key.size() + resultJson.size() + sizeof(CacheEntry);
        evictIfNeeded(entrySize);
        // Insert at front (most recently used)
        entries.push_front({key, resultJson, entrySize, time(nullptr) + ttl});
        index[key] = entries.begin();
        currentBytes += entrySize;
    }

    void evictIfNeeded(size_t newEntrySize) {
        while (currentBytes + newEntrySize > maxBytes && !entries.empty()) {
            // Remove least recently used (back of list)
            currentBytes -= entries.back().sizeBytes;
            index.erase(entries.back().key);
            entries.pop_back();
        }
    }
};
```

**Configuration via `SQL_CacheConfig`:**
```
SQL_CacheConfig ( 20971520 ; 300 )
-- Sets max 20MB per session, default TTL 300 seconds
```

`SQL_CacheStats()` reports current usage: `{"entries":12,"hits":340,"misses":28,"size_bytes":48200,"max_bytes":10485760}`.

---

## Open Questions

- [x] Does FileMaker's SQL engine (via `ExprEnv`) support explicit transactions, or does it auto-commit? → **Auto-commits. No transaction control APIs exist in `ExprEnv`.**
- [x] Can `ExprEnv` APIs be safely called from a background thread, or must everything go through the main FileMaker thread? → **Multi-thread aware but with caveats.** The SDK exposes `ExprEnv::SessionID()` and `ExprEnv::FileID()` explicitly to track multiple clients operating on different threads in the same process (e.g. FileMaker Server). The `FMX_ExternCallStruct` has an `unsafeCalls` boolean flag (true = not on main thread), and `kFMXT_Unsafe` is a defined idle level. This means FileMaker *can* call your plugin from background threads, but you must check `unsafeCalls` and handle thread safety yourself — shared globals (like the DDL queue) must be mutex-protected.
- [x] Does `RowVect` include column name metadata, or only row/column data? → **No column names.** `RowVect` only exposes `Size()`, `IsEmpty()`, and `At(position)` returning a `DataVect`. There is no method to retrieve column names from the result set. **Implication for JSON output:** column names cannot be derived automatically from `ExecuteFileSQL`. Two workarounds: (1) parse them from the SELECT clause in the plugin itself, or (2) require the caller to pass column names as an additional argument, or (3) fall back to positional keys like `{"col1": ..., "col2": ...}`.
- [x] What is the actual type mapping between FileMaker field types and SQL bind parameter types in `DataVect`? → **Fully documented in `FMXData.h`.** The `Data` class carries a `DataType` enum and typed setters/getters. Complete mapping:

  | FileMaker Field Type | `Data::DataType` | Setter | Getter |
  |---|---|---|---|
  | Text | `kDTText` | `SetAsText(Text, Locale)` | `GetAsText()` |
  | Number | `kDTNumber` | `SetAsNumber(FixPt)` | `GetAsNumber()` |
  | Date | `kDTDate` | `SetAsDate(DateTime)` | `GetAsDate()` |
  | Time | `kDTTime` | `SetAsTime(DateTime)` | `GetAsTime()` |
  | Timestamp | `kDTTimeStamp` | `SetAsTimeStamp(DateTime)` | `GetAsTimeStamp()` |
  | Container | `kDTBinary` | `SetBinaryData(BinaryData)` | `GetBinaryData()` |
  | Boolean | `kDTBoolean` | — | `GetAsBoolean()` |
  | Empty/Invalid | `kDTInvalid` | `Clear()` | — |

  All types are fully supported as bind parameters — including `kDTBinary` for containers. `GetNativeType()` allows runtime type inspection on result columns. `ConvertData(type)` allows casting between types.
- [x] Is there a size limit for binary blobs passed through `ExecuteFileSQL` parameters? → **No hard SDK limit, but `uint32` bounds apply.** From `FMXBinaryData.h`: all size values (`GetSize`, `GetTotalSize`, `Add`, `GetData`) use `uint32` → theoretical max ~4GB per stream and ~4GB total across all streams. No documented ceiling beyond that. However three practical notes: (1) `GetData(index, offset, amount, buffer)` supports chunked reads with offset — large blobs are expected; (2) `AddBegin` / `AddAppend` / `AddFinish` (added in FM14) enables streaming writes without loading the entire blob into memory at once — critical for large files; (3) the real ceiling is likely FileMaker's own container storage limit, which is RAM/disk-bound rather than a fixed number. Empirical testing needed for large blob SQL bind performance.
- [x] Can multiple `?` parameters be bound in a single `INSERT` with mixed types (text + container)? → **Yes, fully supported.** `DataVect` is a typed, ordered vector with `PushBack(Data)` / `At(position)` / `Size()`. Each `Data` element carries its own independent `DataType`, so a single `DataVect` can hold `[kDTText, kDTNumber, kDTBinary, kDTDate]` in any combination. Parameters map positionally to `?` placeholders in the SQL string. `AtAsBinaryData(position)` confirms `BinaryData` is a first-class member type of `DataVect`.
- [x] Is `FMX_SetToCurrentEnv` safe to call from the idle callback on FileMaker Server (headless)? → **Potentially unsafe — global pointer race condition.** `FMX_SetToCurrentEnv` is a macro: `(gFMX_ExternCallPtr->cCurrentEnv)(env)`. It reads from `gFMX_ExternCallPtr`, which is a **single global pointer** (`extern FMX_ExternCallPtr gFMX_ExternCallPtr`) shared across all threads. On FileMaker Server (`kFMXT_SASE = 7`, the server scripting process), multiple concurrent client sessions can invoke plugin functions on different threads simultaneously — `unsafeCalls = true` and idle level `kFMXT_Unsafe = 4` both signal this. If two threads overwrite `gFMX_ExternCallPtr` concurrently, calling `FMX_SetToCurrentEnv` on one thread while another is updating the global is a race condition. Note: `kFMXT_Server = 3` explicitly says "This process no longer loads plug-ins" — plugins only run in `kFMXT_SASE`. Practical implication: the DDL queue's use of `FMX_SetToCurrentEnv` in the idle callback is **unsafe on Server without a mutex**. The `Session ID` passed in `parm2` of `kFMXT_Idle` should be used to scope DDL execution to the correct session, and access to `gFMX_ExternCallPtr` must be serialized.
- [x] Null handling: FileMaker empty string vs actual SQL NULL — map to `null` or `""`? → **Design decision: `null` for SQL NULL, `""` for empty string, distinguished via `Data::IsEmpty()` + `Data::GetNativeType()`.** `kDTInvalid` with `IsEmpty() = true` = SQL NULL → serialize as JSON `null`. `kDTText` with empty string content = FileMaker empty → serialize as `""`. Conflating the two into `""` loses information and breaks standard JSON consumers that rely on `null` to mean "absent". This is the only semantically correct mapping.

- [x] Container fields in JSON: skip, `null`, or base64? → **Design decision: tiered approach.** (1) Small containers (< configurable threshold, e.g. 64KB): inline as base64 string with a type hint `{"_type":"container","_encoding":"base64","data":"..."}`. (2) Large containers: placeholder only `{"_type":"container","_size":N,"_fetch":"use SQL_QueryContainer"}` — caller retrieves binary via a dedicated `SQL_QueryContainer` call. Raw base64 of large blobs bloats JSON unacceptably and breaks streaming. This mirrors how REST APIs handle attachments. Skipping silently or returning `null` both lose information about the column's existence and type.

- [x] Column name conflicts: what if two selected columns share the same name (e.g. `SELECT a.id, b.id`)? → **Design decision: auto-suffix with index on conflict.** Since `RowVect` has no column name API, names must either be parsed from the SQL string or provided by the caller. In either case, when two columns resolve to the same name, append `_1`, `_2` etc. — e.g. `"id_1"`, `"id_2"`. This is deterministic, lossless, and consistent with how tools like pandas handle duplicate columns. Silently overwriting (last-wins) loses data; throwing an error is too strict for a SQL tool. Table-qualified names (`"a.id"`, `"b.id"`) are preferable when derivable from the SQL parse, but fall back to index suffixing when not.
- [x] Would a general variadic `SQL_Query` require a fixed max parameter count, or can FileMaker plugin functions be truly variadic via SDK registration? → **Truly variadic is supported.** `RegisterExternalFunction` accepts `maxArgs = -1` which allows an unlimited number of parameters (up to FileMaker's own calculation formula limit). So `SQL_Query(sql ; db ; param1 ; param2 ; ...)` with arbitrary bind values is fully implementable.

---

## Innovative Features — Verification Status

Sources used: FileMaker SQL Reference (Feb 2022), BaseElements Plugin source, SDK headers.

---

### ✅ 1. Schema Introspection — FULLY VERIFIED
**Source:** SQL Reference — system tables are documented and queryable via `ExecuteFileSQL`.

Three system tables available:
| Table | Contents | Since |
|---|---|---|
| `FileMaker_Tables` | Table occurrences: `TableName`, `TableId`, `BaseTableName`, `BaseFileName`, `ModCount` | Always |
| `FileMaker_Fields` | All fields: `TableName`, `FieldName`, `FieldType`, `FieldId`, `FieldClass`, `FieldReps`, `ModCount` | Always |
| `FileMaker_BaseTableFields` | Base table fields only (same columns as above) | FM 19.4.1+ |

System columns available on every table:
- `ROWID` — unique record ID, equivalent to `Get(RecordID)`. Stable identifier for parameterized updates/deletes.
- `ROWMODID` — modification count, equivalent to `Get(RecordModificationCount)`. Key for reactive query change detection.

Additional SQL extensions from SQL Reference:
- `FOR UPDATE` clause — locks selected records for cursor-based positioned updates
- `TRUNCATE TABLE` — fast delete of all rows (no WHERE clause); must be treated as DDL and deferred like `DROP`/`ALTER`
- External container storage: `BLOB EXTERNAL 'path/' SECURE` (encrypted) or `OPEN 'subfolder/'` (unencrypted) — usable in `CREATE TABLE` via `SQL_Execute`

Proposed functions:
```
SQL_Tables ( { databaseName } )              → JSON array from FileMaker_Tables
SQL_Columns ( tableName ; { databaseName } ) → JSON array from FileMaker_Fields
```

---

### ✅ 2. SQL-level Pagination — VERIFIED (with caveats)
**Source:** SQL Reference — `OFFSET` and `FETCH FIRST` are documented SQL-92 extensions.

```sql
SELECT * FROM Contacts ORDER BY LastName OFFSET 25 ROWS FETCH FIRST 10 ROWS ONLY
```

Caveats:
- `OFFSET` / `FETCH FIRST` **not supported in subqueries**
- No server-side cursor API in SDK — pagination is SQL-string-level only
- No true keyset/cursor pagination — offset-based only (subject to skew on inserts)

Proposed function:
```
SQL_QueryPage ( sql ; pageSize ; offset ; { databaseName ; params... } )
→ {"data": [...], "offset": 25, "page_size": 10, "has_more": true}
```

---

### ✅ 3. Batch Execution — VERIFIED (pure plugin implementation)
**Source:** SDK — multiple `ExecuteFileSQL` calls in a loop; BaseElements confirms no native batch API exists.

Implement as: parse JSON array of statements in C++, execute each sequentially, collect per-statement results and errors.

```
SQL_Batch ( jsonStatements ; { databaseName ; stopOnError } )
→ {"results": [{"ok": true}, {"ok": false, "error": "..."}], "executed": 2, "failed": 1}
```

No transaction wrapping possible (auto-commit per statement), but `stopOnError` flag gives partial rollback semantics.

---

### ⚠️ 4. Query Profiling — PARTIAL (no EXPLAIN, but timing is possible)
**Source:** SQL Reference — `EXPLAIN` is **not supported**. SDK headers — no profiling API on `ExprEnv`.

However: `kGet_CurrentTimeUTCMicroseconds` (constant 1133, FM 19.6+) is accessible via `ExprEnv::EvaluateGetFunction()`. Microsecond timestamps before and after `ExecuteFileSQL` give wall-clock execution time.

```
SQL_QueryTimed ( sql ; { databaseName ; params... } )
→ {"data": [...], "execution_us": 1243, "rows": 42}

SQL_LastProfile () → {"execution_us": 1243, "rows": 42, "sql": "SELECT ..."}
```

No execution plan, but execution time measurement is fully implementable.

---

### ⚠️ 4b. Query Analysis (Pseudo-EXPLAIN) — PARTIAL (no native EXPLAIN, but metadata-driven)

**Source:** SQL Reference — `EXPLAIN` is not supported. However, `FileMaker_Fields` and `FileMaker_Tables` provide enough metadata to build a lightweight query analysis.

Since FileMaker SQL has no `EXPLAIN`, the plugin builds an analysis by:
1. Querying `FileMaker_Fields` for all tables referenced in the SQL to list fields and types
2. Running `SELECT COUNT(*)` for row estimates per table
3. Checking whether the query filters by `ROWID` (always indexed) or requires a full table scan
4. Combining with `SQL_QueryTimed` execution timing for empirical measurement

```
SQL_Analyze ( sql ; { databaseName } )
→ {
    "tables": ["Contacts"],
    "row_estimates": {"Contacts": 4200},
    "columns_used": ["FirstName", "LastName"],
    "uses_rowid": false,
    "notes": ["No WHERE clause — full table scan expected"],
    "timing_us": 1243
  }
```

This is not a true execution plan, but it provides actionable hints: which tables are hit, how large they are, and whether the query uses indexed access (`ROWID`) or scans. Combined with `SQL_QueryTimed`, developers can identify slow queries and optimize them.

---

### ✅ 5. Bulk Import — VERIFIED (pure C++ + SQL INSERT)
**Source:** SQL Reference confirms INSERT syntax; BaseElements confirms no native bulk API.

Parse CSV/NDJSON/JSON in C++, build batched INSERT statements or loop `ExecuteFileSQL`. Container import uses `PutAs()` SQL extension documented in the SQL Reference:
```sql
INSERT INTO table (container_col) VALUES(? AS 'filename.pdf')
```

```
SQL_Import ( data ; tableName ; format ; { options } )
-- format: "csv" | "ndjson" | "json"
-- options JSON: {"upsert": true, "keyColumn": "id", "batchSize": 500, "databaseName": "..."}
→ {"inserted": 480, "updated": 20, "failed": 0, "errors": []}
```

**Upsert caveat (TOCTOU race):** FileMaker SQL has no `INSERT OR REPLACE` or `MERGE` statement. An upsert must be implemented as: (1) `SELECT ROWID FROM table WHERE keyColumn = ?` to check existence, then (2) `INSERT` or `UPDATE` accordingly. Since `ExprEnv` auto-commits each statement (no transactions), a concurrent session on Server could insert a record with the same key between step 1 and step 2, causing a duplicate or constraint error.

**Mitigations:**
- **Retry logic:** If INSERT fails (duplicate key), retry as UPDATE. If UPDATE affects 0 rows, retry as INSERT. Loop max 2-3 times.
- **Plugin-level advisory lock:** Use a `std::mutex` per `tableName + keyValue` to serialize upserts for the same record within the same plugin instance. Only works within a single Server process.
- **Accept best-effort:** Document that upsert is not atomic and may produce duplicates under extreme concurrency. For most FileMaker deployments (low concurrency), this is acceptable.

---

### ✅ 6. Reactive Queries / Script Triggers — VERIFIED
**Source:** SDK — `kFMXT_Idle` callback + `FMX_StartScript` are fully supported. `ROWMODID` system column enables row-level change detection via polling.

Pattern: register a watch (SQL + script name + interval) → on idle, re-run SQL and compare result hash → if changed, call `FMX_StartScript`.

```
SQL_Watch ( watchId ; sql ; scriptName ; { intervalSeconds ; databaseName } )
SQL_Unwatch ( watchId )
SQL_WatchList () → JSON
```

Change detection at row level via: `SELECT ROWID, ROWMODID FROM table` — track ROWMODID per ROWID across idle ticks.

---

### ✅ 7. Plugin-level Query Cache — VERIFIED (trivially possible)
**Source:** Pure C++ — no SDK dependency. BaseElements confirms no existing cache in the ecosystem.

In-memory LRU map keyed by `hash(sql + params + databaseName)` with per-entry TTL. Cache invalidated explicitly or on `kFMXT_SchemaChange` / `kFMXT_FileShutdown`.

```
SQL_QueryCached ( sql ; ttlSeconds ; { databaseName ; params... } )
SQL_CacheInvalidate ( { pattern } )
SQL_CacheStats () → {"entries": 12, "hits": 340, "misses": 28, "size_bytes": 48200}
```

---

### ~~8. Cryptographic Utilities~~ — DROPPED (redundant with native FM)
FileMaker already ships a complete native crypto suite: `CryptAuthCode`, `CryptDecrypt`, `CryptDecryptBase64`, `CryptDigest`, `CryptEncrypt`, `CryptEncryptBase64`, `CryptGenerateSignature`, `CryptVerifySignature`. No plugin needed — use native functions directly.

---

### ✅ 9. Container SQL Extensions — VERIFIED (documented in SQL Reference)
**Source:** SQL Reference documents `GetAs()` and `PutAs()` as FileMaker SQL extensions.

```sql
-- Read specific format from container
SELECT GetAs(Company_Logo, 'JPEG') FROM Company_Icons
SELECT GetAs(Company_Logo, DEFAULT) FROM Company_Icons

-- Write with filename
INSERT INTO table (container_col) VALUES(? AS 'report.pdf')
UPDATE table SET container_col = ? AS 'photo.jpg' WHERE ROWID = ?
```

Supported `GetAs` types: `'GIF'`, `'JPEG'`, `'TIFF'`, `'PDF'`, `'PNG'`, `'FILE'`.

Plugin function:
```
SQL_QueryContainer ( sql ; format ; { databaseName ; params... } )
-- Returns the FIRST container value from the result set as kDTBinary
-- Plugin auto-appends FETCH FIRST ROW ONLY if not already present in the SQL
-- (FileMaker syntax: FETCH FIRST 1 ROW ONLY — not LIMIT)
-- format: "JPEG" | "PNG" | "PDF" | "FILE" | "DEFAULT"
→ container result (kDTBinary)
```

**Single-row constraint:** A plugin function returns a single `Data` result. If the SELECT yields multiple rows of container data, only one can be returned. The plugin always enforces single-row by appending `FETCH FIRST ROW ONLY` to the SQL if no `FETCH FIRST` clause is detected. For multi-row container extraction, use `SQL_Query` with base64 encoding or iterate with `WHERE ROWID = ?`.

---

### ❌ 10. Change Data Capture (record-level) — NOT POSSIBLE via SDK
**Source:** SDK headers — `kFMXT_SchemaChange` is schema-only (DDL events). No record insert/update/delete notification callbacks exist. The only workaround is ROWMODID polling on idle (covered by Reactive Queries above), which is pull-based not push-based.

---

### ❌ 11. Window Functions / CTEs — NOT SUPPORTED by FileMaker SQL engine
**Source:** SQL Reference — window functions (`OVER`, `PARTITION BY`, `ROW_NUMBER`, `RANK`) and CTEs (`WITH` clause) are not mentioned anywhere in the reference. FileMaker's SQL is SQL-92 entry-level; these are SQL:2003+ features.

---

### 🔍 Note: FileMaker 21/22 Has a Full Native AI Platform
FileMaker 21/22 ships native AI/LLM/embedding capabilities (`GetEmbedding`, `CosineSimilarity`, `Generate Response from Model`, RAG, Core ML, etc.). These are out of scope for this plugin. Super SQL focuses exclusively on enhancing SQL data access capabilities.

---

## Minimum FM Version Requirements

The plugin uses features introduced across multiple FileMaker versions. Feature detection at init (via `extnVersion`) gates availability:

| Feature | Minimum FM Version | API Version |
|---|---|---|
| Core SQL (`ExecuteFileSQL`, parameterized) | FM 13 | 54 |
| `BinaryData` streaming (`AddBegin`/`AddAppend`) | FM 14 | 55 |
| `SessionID()` / `FileID()` | FM 15 | 56 |
| Session/File shutdown callbacks | FM 15 | 56 |
| Script step registration (`RegisterScriptStep`) | FM 16 | 57 |
| Error detail (`kPluginErrResult1-8`) | FM 16 | 57 |
| `EvaluateGetFunction` | FM 18 | 60 |
| Microsecond timing (`kGet_CurrentTimeUTCMicroseconds`) | FM 19.6 | 68 |
| `kFMXT_SchemaChange` callback | FM 21.1 | 75 |

**Recommended minimum:** FM 19.6 (API 68) for the full feature set minus schema change callback. Core SQL functions work on FM 13+. Features unavailable on the current host are simply not registered — `SQL_Version()` reports which features are active.

---

## Verified Feature Priority Stack

| Priority | Feature | Status | Effort |
|---|---|---|---|
| 1 | Schema Introspection (`SQL_Tables`, `SQL_Columns`) | ✅ Verified | Low |
| 2 | Container SQL (`GetAs` / `PutAs`) | ✅ Verified | Low |
| 3 | SQL-level Pagination (`OFFSET` / `FETCH FIRST`) | ✅ Verified | Low |
| 4 | Batch Execution (`SQL_Batch`) | ✅ Verified | Medium |
| 5 | Query Profiling — timing only, no EXPLAIN | ⚠️ Partial | Low |
| 5b | Query Analysis — pseudo-EXPLAIN (`SQL_Analyze`) | ⚠️ Partial | Medium |
| 6 | Bulk Import (`SQL_Import`) | ✅ Verified | Medium |
| 7 | Reactive Queries (`SQL_Watch`) | ✅ Verified | Medium |
| 8 | Query Cache — memory-bounded LRU (`SQL_QueryCached`) | ✅ Trivial | Medium |
| 9 | Error Reporting (`kPluginErrResult` + JSON diagnostics) | ✅ Verified | Low |
| 10 | Per-Session State Scoping (Server-safe globals) | ✅ Verified | Medium |
| 11 | Feature Detection at Init (`extnVersion` gating) | ✅ Verified | Low |
| 12 | Smart Cache Invalidation (`kFMXT_SchemaChange` + `ModCount` fallback) | ✅ Verified | Medium |
| 13 | Column Name Resolution (`FileMaker_Fields` query) | ✅ Verified | Medium |
| 14 | Plugin Version / Info (`SQL_Version`) | ✅ Trivial | Low |
| 15 | Script Step for DDL (`RegisterScriptStep`) | ✅ Verified | Medium |
| 16 | ~~Crypto Utilities~~ | ❌ Dropped — native FM (`CryptDigest`, `CryptEncrypt`, etc.) | — |
| 17 | GIS / Spatial | ✅ Verified (GEOS lib) — future dedicated plugin | High |
| 18 | Record-level CDC | ❌ Not possible | — |
| 19 | Window Functions / CTEs | ❌ FM SQL-92 only | — |
