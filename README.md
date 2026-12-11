# nBCN_SQL -- FileMaker SQL Plugin

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

A modern FileMaker plugin built on the Claris FileMaker Plugin SDK (26.0.3.307, `kCurrentExtnVersion = 77`) that closes the gaps left by native `ExecuteSQL()` and existing third-party solutions. JSON-first output, parameterized queries, DDL/DML support, container handling, caching, reactive queries, and more.

---

## Motivation

FileMaker's native `ExecuteSQL()` is **SELECT-only**. Existing plugins expose the privileged SDK APIs (`ExprEnv::ExecuteFileSQL`) for DDL+DML but lack:

- Parameterized query support (SQL injection protection)
- JSON output
- Container field INSERT/UPDATE via SQL bind parameters
- Per-session state scoping (unsafe on FileMaker Server)
- Query caching, profiling, or reactive notifications

nBCN_SQL addresses all of these with a single, cohesive plugin.

---

## Feature Overview

| Feature | Native FM | Other plugins | nBCN_SQL |
|---|---|---|---|
| SELECT | Yes | Yes | Yes |
| DDL / DML / TRUNCATE | No | Yes | Yes |
| JSON output | No | No | Yes |
| Parameterized queries | Yes (SELECT only) | No | Yes |
| Container INSERT via SQL | No | No | Yes |
| Container SELECT by format | No | Partial | Yes |
| Pagination (OFFSET/FETCH FIRST) | No | No | Yes |
| Batch execution | No | No | Yes |
| Bulk import (CSV/JSON/NDJSON) | No | No | Yes |
| Query cache (LRU + TTL) | No | No | Yes |
| Execution time profiling | No | No | Yes |
| Schema introspection (JSON) | No | No | Yes |
| Reactive queries / script triggers | No | No | Yes |
| Structured error reporting (JSON) | No | No | Yes |
| Query analysis (pseudo-EXPLAIN) | No | No | Yes |
| Per-session state (Server-safe) | n/a | No | Yes |
| GIS / Spatial (future) | No | No | Planned |

---

## Function Reference

### Query

| Function | Description |
|---|---|
| `SQL_Query( sql ; { db ; param1 ; param2 ; ... } )` | SELECT with JSON array output, parameterized, variadic |
| `SQL_QueryPage( sql ; pageSize ; offset ; { db ; params... } )` | Paginated SELECT via OFFSET/FETCH FIRST |
| `SQL_QueryRaw( sql ; colSep ; rowSep ; { db } )` | Legacy separator-delimited output |
| `SQL_QueryCached( sql ; ttlSeconds ; { db ; params... } )` | SELECT with in-memory LRU cache |
| `SQL_QueryTimed( sql ; { db ; params... } )` | SELECT with microsecond execution timing |

### Write

| Function | Description |
|---|---|
| `SQL_Execute( sql ; { db ; param1 ; param2 ; ... } )` | DDL/DML: CREATE, ALTER, DROP, TRUNCATE, INSERT, UPDATE, DELETE |
| `SQL_Batch( jsonStatements ; { db ; stopOnError } )` | Sequential execution of a JSON array of SQL statements |
| `SQL_Import( data ; tableName ; format ; { optionsJson } )` | Bulk insert from CSV/JSON/NDJSON |

### DDL Status

| Function | Description |
|---|---|
| `SQL_DDLStatus()` | Returns status/error of last deferred DDL command |

### Container

| Function | Description |
|---|---|
| `SQL_QueryContainer( sql ; format ; { db ; params... } )` | Returns first container value as binary. Formats: JPEG, PNG, PDF, FILE, DEFAULT |

### Schema

| Function | Description |
|---|---|
| `SQL_Tables( { db } )` | JSON array of table metadata from `FileMaker_Tables` |
| `SQL_Columns( tableName ; { db } )` | JSON array of field metadata from `FileMaker_Fields` |

On FileMaker 26.x, `SQL_Columns` also returns custom field display names (Manage Database > Fields > Options > Advanced > Customize field display names). Two columns are appended to the `{columns, data}` result: `display_names` (the full JSON object from `FieldDisplayNames`) and `sql_name` (its `fm_sql` value, falling back to `fm_common`). Each row is `null` for a field without display names. The columns are added only when at least one field in the table has display names, so output is unchanged on older hosts and for unnamed tables. `FieldName` stays the original name.

### Cache Management

| Function | Description |
|---|---|
| `SQL_CacheInvalidate( { pattern } )` | Invalidate cache entries matching pattern |
| `SQL_CacheStats()` | Cache statistics: entries, hits, misses, size |
| `SQL_CacheConfig( { maxBytes ; defaultTTL } )` | Configure per-session LRU cache limits |

### Reactive Queries

| Function | Description |
|---|---|
| `SQL_Watch( watchId ; sql ; scriptName ; { interval ; db } )` | Register a polling query that triggers a script on change |
| `SQL_Unwatch( watchId )` | Remove a watch |
| `SQL_WatchList()` | JSON list of active watches |

### Profiling & Analysis

| Function | Description |
|---|---|
| `SQL_LastProfile()` | Last query execution details (timing, rows, SQL) |
| `SQL_Analyze( sql ; { db } )` | Pseudo-EXPLAIN: table metadata, row estimates, index hints |

### Utility

| Function | Description |
|---|---|
| `SQL_Version()` | Plugin version, build date, FM version, active features |

---

## Architecture

### Plugin ID

4-character plugin ID embedded in the Options String (positions 1-4) and used in all `QuadChar` registrations. Must match across `kFMXT_OptionsStr`, `RegisterExternalFunctionEx`, and `Info.plist` (`CFBundleSignature`).

### Entry Point

Standard FileMaker plugin entry point dispatching `kFMXT_Init`, `kFMXT_Idle`, `kFMXT_Shutdown`, `kFMXT_GetString`, and lifecycle notifications (`kFMXT_SessionShutdown`, `kFMXT_FileShutdown`, `kFMXT_SchemaChange`).

### Options String (11 characters)

```
Position:  1234 5 6 7 8 9 10 11
Example:  "nBCN 1 Y n Y Y Y  n"
           ----               -
            |   | | | | | |  +-- Always "n"
            |   | | | | | +---- "Y" = Session/File/Schema notifications
            |   | | | | +------ "Y" = Idle messages
            |   | | | +-------- "Y" = Init/Shutdown messages
            |   | | +---------- Always "n"
            |   | +------------ "Y" = Configure button
            |   +-------------- Always "1"
            +------------------ 4-char Plugin ID
```

### Per-Session State (Server-Safe)

All mutable state is keyed by `ExprEnv::SessionID()` to prevent cross-session contamination on FileMaker Server (`kFMXT_SASE`). State maps protected by `std::mutex`:

- DDL queues (per-session)
- Query caches (per-session LRU)
- Watch lists (per-session)
- Profile data (per-session)

Cleanup occurs on `kFMXT_SessionShutdown`.

### DDL Deferral

DDL commands (ALTER, CREATE, DROP, TRUNCATE) cannot execute synchronously inside a calculation context. They are queued per-session and executed on the next `kFMXT_Idle` callback via `FMX_SetToCurrentEnv`. `SQL_DDLStatus()` allows polling for completion. A registered script step alternative is also provided for DDL (FM 16+).

### Error Reporting

Uses `kPluginErrResult1` (FM 16+) to populate `Get(LastExternalErrorDetail)` with structured JSON:

```json
{"error": 8309, "sql": "SELECT * FROM BadTable", "message": "Table not found"}
```

### Feature Detection

At `kFMXT_Init`, the host's `extnVersion` gates feature registration:

| Feature | Minimum FM | API Version |
|---|---|---|
| Core SQL (parameterized) | FM 13 | 54 |
| BinaryData streaming | FM 14 | 55 |
| SessionID / FileID | FM 15 | 56 |
| Script steps, error detail | FM 16 | 57 |
| EvaluateGetFunction | FM 18 | 60 |
| Microsecond timing | FM 19.6 | 68 |
| Schema change callback | FM 21.1 | 75 |
| Field display names (`SQL_Columns`) | FM 26.0 | 77 |

`SQL_Version()` reports which features are active on the current host.

---

## Compatibility

- Plugin version 1.0.11, built against Plug-in SDK 26.0.3.307 (API 77, `kCurrentExtnVersion = 77`).
- Loads on FileMaker Pro and FileMaker Server 22 through 26.x. Functions that need newer host APIs are registered only when the host reports them (minimum API 54; schema change notifications need 21.1+, API 75).
- macOS only in this release. Windows and Linux builds are not included.
- FileMaker Pro 26.1 clients should not connect to Server 21 or earlier hosts.

---

## Build Configuration

### Platforms

| Platform | Toolchain | Output |
|---|---|---|
| macOS | Xcode 12.4+, C++17, Universal (arm64 + x86_64) | `.fmplugin` bundle |
| Windows | Visual Studio 2017+, /MD | `.fmx` (32-bit), `.fmx64` (64-bit) |
| Linux | CMake 3.22+, Ubuntu 22/24, x64/arm64 | `.fmx` |

### Dependencies

- **Claris FileMaker Plugin SDK 26.0.3.307** -- headers in `Headers/FMWrapper/`, libraries in `Libraries/`
- **nlohmann/json** -- header-only JSON library (bundled)

### Unified Bundle Format

Single `.fmplugin` folder distributable for all desktop platforms:

```
nBCN_SQL.fmplugin/
    Contents/
        MacOS/
            nBCN_SQL                    (macOS universal binary)
        Resources/
            Linux/
                nBCN_SQL.fmx            (Linux binary)
            Windows/
                nBCN_SQL.fmx            (Windows 32-bit)
                nBCN_SQL.fmx64          (Windows 64-bit)
        Info.plist
        PkgInfo                         ("FMXTnBCN")
```

### Code Signing

Required since FileMaker 18 for automatic loading. Sign the bundle **after** adding all platform binaries:

```bash
codesign --force --sign "Developer ID Application: Name (TEAMID)" \
    --options runtime nBCN_SQL.fmplugin
```

**Signing status of the 1.0.11 zip in `dist/`:** this is a development build. It is signed with an Apple Development certificate (`fsans@ntwk.es`, team `VM863Z55XF`), it is **not notarized**, and Gatekeeper rejects it (`spctl` reports `rejected`). On another Mac, macOS may block it and FileMaker Pro may not load it. To use it, re-sign it with your own Developer ID Application certificate, then notarize and staple it. Users who need a notarized build should wait for a release signed with a Developer ID certificate.

---

## Project Structure

```
nBCN_SQL/
├── Headers/
│   └── FMWrapper/              SDK headers (FMXExtern.h, FMXCalcEngine.h, etc.)
├── Libraries/                  SDK libraries (Mac, Win, Linux)
├── SQL.md                      Detailed design document
├── FMPLUGINS.md                FileMaker Plugin SDK reference
├── filemakerPluginSDK.txt      SDK changelog and overview
└── README.md                   This file
```

---

## Known Limitations

- **No transactions** -- Each SQL statement auto-commits. The SDK exposes no `BeginTransaction` / `Commit` / `Rollback` APIs.
- **No multi-database JOINs** -- Each SQL statement targets one open file via the `databaseName` parameter. Cross-file JOINs in a single statement are not supported.
- **No window functions or CTEs** -- FileMaker SQL is SQL-92 entry-level. `OVER`, `PARTITION BY`, `ROW_NUMBER`, `WITH` are not available.
- **No record-level change data capture** -- `kFMXT_SchemaChange` is schema-only (DDL events, server only). Record-level change detection relies on ROWMODID polling.
- **Reactive query timing** -- On desktop, idle fires infrequently (~30-60s). On Server, sub-10s polling is achievable.
- **Column names not in RowVect** -- JSON keys are resolved via `FileMaker_Fields` metadata cache, caller-supplied names, or positional fallback.

---

## Contributing

We welcome contributions! Please see the [CONTRIBUTING.md](CONTRIBUTING.md) file for guidelines on how to contribute to this project.

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

### Third-Party Licenses

This project includes the following third-party libraries:

- **nlohmann/json** (MIT License) - Header-only JSON library for modern C++
  - Copyright (c) 2013-2024 Niels Lohmann
  - Licensed under the MIT License
  - Source: https://github.com/nlohmann/json
  - Bundled as header-only library in `nlohmann/json.hpp`
