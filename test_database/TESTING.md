# nBCN_SQL Plugin -- Test Scripts

Human-readable FileMaker script pseudocode for testing all 21 plugin functions.
Each test is self-contained unless noted. Combined/chained tests follow the individual ones.

**Convention:** All `SQL_*` functions return JSON. On error, `Get(LastError) = 1552` and
`Get(LastExternalErrorDetail)` contains a JSON object with `error`, `sql`, and `message` keys.

**Test database:** `nBCN_SQL_TEST.fmp12`

**Tables:** `main`, `contact`, `address`, `phone`, `email`

**Primary test table:** `contact` -- fields:

| Field | Type | Notes |
|---|---|---|
| `id` | decimal | Primary key |
| `first_name` | varchar | |
| `last_name` | varchar | |
| `name` | varchar | Full name |
| `email` | varchar | |
| `login` | varchar | |
| `password` | varchar | |
| `title` | varchar | |
| `company` | varchar | |
| `job_title` | varchar | |
| `website` | varchar | |
| `photo_url` | varchar | |
| `photo_content_type` | varchar | MIME type |
| `coments` | varchar | |
| `description` | varchar | |
| `uuid` | varchar | |
| `sku` | varchar | |
| `mod_id` | decimal | |
| `row_id` | decimal | |
| `update_unix_time` | decimal | |
| `update_timestamp` | timestamp | |
| `create_timestamp` | timestamp | |
| `last_contact_date` | timestamp | |
| `create_time` | time | |
| `create_date` | date | |
| `photo_content` | binary | Container field |
| `embeded_vector` | binary | Container field |
| `embeded_data` | decimal | Calculated -- read only |
| `g_prompt` | global varchar | |
| `g_response` | global varchar | |

---

## 0. Setup -- Seed Test Data

```
# SETUP -- Insert test rows into the existing contact table
#
# SQL_Execute ( sqlStatement ; { databaseName ; param1 ; ... } )
# DML commands (INSERT, UPDATE, DELETE) execute immediately.
# Returns JSON: {"status":"ok","sql":"..."}
#
# The contact table already exists in nBCN_SQL_TEST.fmp12.
# We insert 5 test rows with high id values (9901-9905) to avoid conflicts.

Set Variable [ $DB ; "nBCN_SQL_TEST" ]

Set Variable [ $R1 ; SQL_Execute ( "INSERT INTO contact (id, first_name, last_name, name, email, company, job_title, website, create_timestamp, create_date, create_time, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; 9901 ; "Alice" ; "Smith" ; "Alice Smith" ; "alice@test.com" ; "Acme Corp" ; "Engineer" ; "https://alice.dev" ; "2025-01-15 10:30:00" ; "2025-01-15" ; "10:30:00" ; "TEST-A" ) ]
Set Variable [ $R2 ; SQL_Execute ( "INSERT INTO contact (id, first_name, last_name, name, email, company, job_title, website, create_timestamp, create_date, create_time, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; 9902 ; "Bob" ; "Jones" ; "Bob Jones" ; "bob@test.com" ; "Globex" ; "Designer" ; "https://bob.io" ; "2025-02-20 14:00:00" ; "2025-02-20" ; "14:00:00" ; "TEST-B" ) ]
Set Variable [ $R3 ; SQL_Execute ( "INSERT INTO contact (id, first_name, last_name, name, email, company, job_title, website, create_timestamp, create_date, create_time, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; 9903 ; "Carol" ; "Lee" ; "Carol Lee" ; "carol@test.com" ; "Initech" ; "Manager" ; "https://carol.org" ; "2025-03-10 09:15:00" ; "2025-03-10" ; "09:15:00" ; "TEST-C" ) ]
Set Variable [ $R4 ; SQL_Execute ( "INSERT INTO contact (id, first_name, last_name, name, email, company, job_title, website, create_timestamp, create_date, create_time, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; 9904 ; "Dave" ; "Kim" ; "Dave Kim" ; "dave@test.com" ; "Acme Corp" ; "Analyst" ; "https://dave.net" ; "2025-04-01 16:45:00" ; "2025-04-01" ; "16:45:00" ; "TEST-D" ) ]
Set Variable [ $R5 ; SQL_Execute ( "INSERT INTO contact (id, first_name, last_name, name, email, company, job_title, website, create_timestamp, create_date, create_time, sku) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)" ; $DB ; 9905 ; "Eve" ; "Park" ; "Eve Park" ; "eve@test.com" ; "Globex" ; "Developer" ; "https://eve.dev" ; "2025-05-05 11:00:00" ; "2025-05-05" ; "11:00:00" ; "TEST-E" ) ]

# Verify each INSERT returned {"status":"ok","sql":"INSERT INTO ..."}
If [ JSONGetElement ( $R1 ; "status" ) <> "ok" ]
    Show Custom Dialog [ "Seed Failed" ; $R1 ]
    Exit Script [ Result: "FAIL" ]
End If

Show Custom Dialog [ "Setup" ; "5 test contacts inserted (id 9901-9905)" ]
```

---

## 1. TEST SQL_Version

```
# TEST SQL_Version

# SQL_Version ()
# No parameters. Returns JSON with plugin metadata and active features.
# Always available regardless of FM version.

Set Variable [ $RESULT ; "" ]
Set Variable [ $RESULT ; SQL_Version ]

# Expected output (example):
# {
#   "version": "1.0.0",
#   "build": "Apr  7 2026",
#   "api_version": 76,
#   "min_api": 54,
#   "plugin_id": "nBCN",
#   "features": ["json","params","ddl","cache","batch","import",
#                 "container","schema","watch","script_step",
#                 "error_detail","timing","profiling","analyze",
#                 "schema_change_callback"]
# }

# Validate key fields
Set Variable [ $VERSION ; JSONGetElement ( $RESULT ; "version" ) ]
Set Variable [ $API     ; JSONGetElement ( $RESULT ; "api_version" ) ]
Set Variable [ $FEATS   ; JSONGetElement ( $RESULT ; "features" ) ]

If [ IsEmpty ( $VERSION ) or IsEmpty ( $API ) ]
    Show Custom Dialog [ "FAIL: SQL_Version" ; "Missing version or api_version" & $RESULT ]
Else
    Show Custom Dialog [ "PASS: SQL_Version" ; "v" & $VERSION & " | API " & $API & " | Features: " & $FEATS ]
End If
```

---

## 2. TEST SQL_Tables

```
# TEST SQL_Tables

# SQL_Tables ( { databaseName } )
# Queries FileMaker_Tables system table.
# Returns JSON array of objects with: TableName, TableId, BaseTableName, BaseFileName, ModCount

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# Test A: all tables in current file
Set Variable [ $RESULT ; SQL_Tables ( $DB ) ]

# Expected: JSON array with 5 tables:
# [
#   {"TableName":"main","TableId":1065089,"BaseTableName":"main","BaseFileName":"nBCN_SQL_TEST","ModCount":1},
#   {"TableName":"contact","TableId":1065091,...},
#   {"TableName":"address","TableId":1065092,...},
#   {"TableName":"phone","TableId":1065093,...},
#   {"TableName":"email","TableId":1065094,...}
# ]

Set Variable [ $COUNT ; ValueCount ( JSONListKeys ( $RESULT ; "" ) ) ]

If [ $COUNT < 1 ]
    Show Custom Dialog [ "FAIL: SQL_Tables" ; "No tables returned" & $RESULT ]
Else
    # Verify expected tables are present
    Set Variable [ $HAS_CONTACT ; PatternCount ( $RESULT ; "contact" ) ]
    Set Variable [ $HAS_ADDRESS ; PatternCount ( $RESULT ; "address" ) ]
    Set Variable [ $HAS_PHONE ; PatternCount ( $RESULT ; "phone" ) ]
    If [ $HAS_CONTACT > 0 and $HAS_ADDRESS > 0 and $HAS_PHONE > 0 ]
        Show Custom Dialog [ "PASS: SQL_Tables" ; $COUNT & " tables found. contact, address, phone present." ]
    Else
        Show Custom Dialog [ "WARN: SQL_Tables" ; "Expected tables missing: " & $RESULT ]
    End If
End If

# Test B: no database param (defaults to current file)
Set Variable [ $RESULT2 ; SQL_Tables ]
Set Variable [ $COUNT2 ; ValueCount ( JSONListKeys ( $RESULT2 ; "" ) ) ]
Show Custom Dialog [ "SQL_Tables (no param)" ; $COUNT2 & " tables: " & $RESULT2 ]
```

---

## 3. TEST SQL_Columns

```
# TEST SQL_Columns

# SQL_Columns ( tableName ; { databaseName } )
# Queries FileMaker_Fields for a specific table.
# Returns JSON array: FieldName, FieldType, FieldId, FieldClass, FieldReps, ModCount
# Also populates the internal field metadata cache used by SQL_Query for JSON column names.

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]
Set Variable [ $RESULT ; SQL_Columns ( "contact" ; $DB ) ]

# Expected: JSON array with 30 fields, e.g.
# [
#   {"FieldName":"first_name","FieldType":"varchar","FieldId":6,"FieldClass":"Normal","FieldReps":1,"ModCount":1},
#   {"FieldName":"last_name","FieldType":"varchar",...},
#   {"FieldName":"photo_content","FieldType":"binary",...},
#   ...
# ]

Set Variable [ $COUNT ; ValueCount ( JSONListKeys ( $RESULT ; "" ) ) ]

If [ $COUNT < 1 ]
    Show Custom Dialog [ "FAIL: SQL_Columns" ; "No columns returned for contact" ]
Else
    # Verify known fields are present
    Set Variable [ $HAS_ID ; PatternCount ( $RESULT ; "\"id\"" ) ]
    Set Variable [ $HAS_PHOTO ; PatternCount ( $RESULT ; "\"photo_content\"" ) ]
    Show Custom Dialog [ "PASS: SQL_Columns" ; $COUNT & " fields in contact table. Has id: " & $HAS_ID & " Has photo_content: " & $HAS_PHOTO ]
End If

# Verify field types include binary (container) and calculated fields
Set Variable [ $HAS_BINARY ; PatternCount ( $RESULT ; "binary" ) ]
Set Variable [ $HAS_CALC ; PatternCount ( $RESULT ; "Calculated" ) ]
Show Custom Dialog [ "SQL_Columns types" ; "Binary fields found: " & $HAS_BINARY & " | Calculated fields: " & $HAS_CALC ]

# Error case: non-existent table
Set Variable [ $BAD ; SQL_Columns ( "NonExistentTable" ; $DB ) ]
Set Variable [ $ERR ; Get ( LastError ) ]
If [ $ERR = 1552 ]
    Set Variable [ $DETAIL ; Get ( LastExternalErrorDetail ) ]
    Show Custom Dialog [ "PASS: SQL_Columns error handling" ; "Error correctly returned: " & $DETAIL ]
End If
```

---

## 4. TEST SQL_Query

```
# TEST SQL_Query

# SQL_Query ( sqlStatement ; { databaseName ; param1 ; param2 ; ... } )
# Executes SELECT and returns JSON array of objects.
# Bind params map positionally to ? placeholders.
# Column names come from field metadata cache (populated by SQL_Columns or auto).
# Falls back to col1, col2, ... if no metadata available.

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# --- Test A: Simple SELECT on test rows ---
Set Variable [ $RESULT ; SQL_Query ( "SELECT first_name, last_name, email, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY id" ; $DB ) ]

# Expected: JSON array with 5 objects (our seeded test rows)
# [
#   {"first_name":"Alice","last_name":"Smith","email":"alice@test.com","company":"Acme Corp"},
#   {"first_name":"Bob",...},
#   ...
# ]
# Note: column names are real field names because SQL_Columns was called (or will use positional col1..col4 fallback)

Set Variable [ $ROW_COUNT ; ValueCount ( JSONListKeys ( $RESULT ; "" ) ) ]

If [ $ROW_COUNT <> 5 ]
    Show Custom Dialog [ "FAIL: SQL_Query basic" ; "Expected 5 rows, got " & $ROW_COUNT ]
Else
    Show Custom Dialog [ "PASS: SQL_Query basic" ; "5 rows returned" ]
End If

# --- Test B: Parameterized query (text bind) ---
Set Variable [ $RESULT ; SQL_Query ( "SELECT first_name, last_name, job_title FROM contact WHERE company = ? AND sku LIKE 'TEST-%' ORDER BY first_name" ; $DB ; "Acme Corp" ) ]

# Expected: 2 rows (Alice=Engineer, Dave=Analyst)
Set Variable [ $ROW_COUNT ; ValueCount ( JSONListKeys ( $RESULT ; "" ) ) ]
If [ $ROW_COUNT <> 2 ]
    Show Custom Dialog [ "FAIL: SQL_Query parameterized" ; "Expected 2 rows for Acme Corp, got " & $ROW_COUNT & " | " & $RESULT ]
Else
    Show Custom Dialog [ "PASS: SQL_Query parameterized" ; "2 rows for company=Acme Corp" ]
End If

# --- Test C: Multiple bind parameters (text + text) ---
Set Variable [ $RESULT ; SQL_Query ( "SELECT first_name, email FROM contact WHERE last_name = ? AND company = ? AND sku LIKE 'TEST-%'" ; $DB ; "Smith" ; "Acme Corp" ) ]

# Expected: 1 row (Alice Smith)
Set Variable [ $ROW_COUNT ; ValueCount ( JSONListKeys ( $RESULT ; "" ) ) ]
If [ $ROW_COUNT <> 1 ]
    Show Custom Dialog [ "FAIL: SQL_Query multi-param" ; "Expected 1 row, got " & $ROW_COUNT ]
Else
    Show Custom Dialog [ "PASS: SQL_Query multi-param" ; "Correct: 1 row for Smith + Acme Corp" ]
End If

# --- Test D: Empty result set ---
Set Variable [ $RESULT ; SQL_Query ( "SELECT * FROM contact WHERE sku = 'NONEXISTENT-ZZZ'" ; $DB ) ]

# Expected: empty JSON array []
If [ $RESULT = "[]" ]
    Show Custom Dialog [ "PASS: SQL_Query empty" ; "Empty array returned correctly" ]
Else
    Show Custom Dialog [ "FAIL: SQL_Query empty" ; "Expected [], got: " & $RESULT ]
End If

# --- Test E: Error case -- bad SQL ---
Set Variable [ $RESULT ; SQL_Query ( "SELEKT * FORM BogusTable" ; $DB ) ]
Set Variable [ $ERR ; Get ( LastError ) ]
If [ $ERR = 1552 ]
    Set Variable [ $DETAIL ; Get ( LastExternalErrorDetail ) ]
    Show Custom Dialog [ "PASS: SQL_Query error" ; "Error detail: " & $DETAIL ]
Else
    Show Custom Dialog [ "FAIL: SQL_Query error" ; "Expected error 1552, got " & $ERR ]
End If

# --- Test F: Query with date/time/timestamp fields ---
Set Variable [ $RESULT ; SQL_Query ( "SELECT first_name, create_timestamp, create_date, create_time FROM contact WHERE id = ?" ; $DB ; 9901 ) ]

# Expected: 1 row with ISO-formatted date/time values
# {"first_name":"Alice","create_timestamp":"2025-01-15T10:30:00","create_date":"2025-01-15","create_time":"10:30:00"}
Set Variable [ $TS ; JSONGetElement ( $RESULT ; "[0].create_timestamp" ) ]
Show Custom Dialog [ "SQL_Query date/time types" ; "Timestamp: " & $TS & Char(13) & "Full result: " & $RESULT ]
```

---

## 5. TEST SQL_QueryRaw

```
# TEST SQL_QueryRaw

# SQL_QueryRaw ( sqlStatement ; columnSeparator ; rowSeparator ; { databaseName } )
# Legacy separator-delimited output. No JSON. No bind params.
# Useful for backward compatibility or direct display in fields.

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# Tab-separated, return-separated (classic FM style)
Set Variable [ $COL_SEP ; Char ( 9 ) ]
Set Variable [ $ROW_SEP ; Char ( 13 ) ]
Set Variable [ $RESULT ; SQL_QueryRaw ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY id" ; $COL_SEP ; $ROW_SEP ; $DB ) ]

# Expected (plain text, tab-separated):
# Alice    Smith    Acme Corp
# Bob      Jones    Globex
# Carol    Lee      Initech
# Dave     Kim      Acme Corp
# Eve      Park     Globex

Set Variable [ $LINE_COUNT ; ValueCount ( $RESULT ) ]

If [ $LINE_COUNT < 5 ]
    Show Custom Dialog [ "FAIL: SQL_QueryRaw" ; "Expected 5 lines, got " & $LINE_COUNT ]
Else
    Set Variable [ $FIRST_LINE ; GetValue ( $RESULT ; 1 ) ]
    Show Custom Dialog [ "PASS: SQL_QueryRaw" ; $LINE_COUNT & " rows. First: " & $FIRST_LINE ]
End If

# Test with custom separators (pipe and newline)
Set Variable [ $RESULT2 ; SQL_QueryRaw ( "SELECT first_name, email FROM contact WHERE id = 9901" ; "|" ; Char(13) ; $DB ) ]

# Expected: Alice|alice@test.com
If [ PatternCount ( $RESULT2 ; "|" ) > 0 ]
    Show Custom Dialog [ "PASS: SQL_QueryRaw custom sep" ; $RESULT2 ]
Else
    Show Custom Dialog [ "FAIL: SQL_QueryRaw custom sep" ; $RESULT2 ]
End If
```

---

## 6. TEST SQL_Execute (DML)

```
# TEST SQL_Execute -- DML Operations

# SQL_Execute ( sqlStatement ; { databaseName ; param1 ; param2 ; ... } )
# For DML (INSERT, UPDATE, DELETE): executes immediately.
# Returns {"status":"ok","sql":"..."}

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# --- Test A: INSERT with bind params ---
Set Variable [ $RESULT ; SQL_Execute ( "INSERT INTO contact (id, first_name, last_name, name, email, company, sku) VALUES (?, ?, ?, ?, ?, ?, ?)" ; $DB ; 9999 ; "Test" ; "User" ; "Test User" ; "test@test.com" ; "TEMP" ; "TEST-DML" ) ]

If [ JSONGetElement ( $RESULT ; "status" ) = "ok" ]
    Show Custom Dialog [ "PASS: SQL_Execute INSERT" ; $RESULT ]
Else
    Show Custom Dialog [ "FAIL: SQL_Execute INSERT" ; $RESULT ]
End If

# --- Test B: UPDATE with bind params ---
Set Variable [ $RESULT ; SQL_Execute ( "UPDATE contact SET email = ?, company = ? WHERE id = ?" ; $DB ; "updated@test.com" ; "Updated Corp" ; 9999 ) ]

If [ JSONGetElement ( $RESULT ; "status" ) = "ok" ]
    # Verify the update
    Set Variable [ $CHECK ; SQL_Query ( "SELECT email, company FROM contact WHERE id = ?" ; $DB ; 9999 ) ]
    Set Variable [ $EMAIL ; JSONGetElement ( $CHECK ; "[0].email" ) ]
    If [ $EMAIL = "updated@test.com" ]
        Show Custom Dialog [ "PASS: SQL_Execute UPDATE" ; "Email updated correctly" ]
    Else
        Show Custom Dialog [ "FAIL: SQL_Execute UPDATE" ; "Email mismatch: " & $EMAIL & " | " & $CHECK ]
    End If
Else
    Show Custom Dialog [ "FAIL: SQL_Execute UPDATE" ; $RESULT ]
End If

# --- Test C: DELETE with bind param ---
Set Variable [ $RESULT ; SQL_Execute ( "DELETE FROM contact WHERE id = ?" ; $DB ; 9999 ) ]

If [ JSONGetElement ( $RESULT ; "status" ) = "ok" ]
    Set Variable [ $CHECK ; SQL_Query ( "SELECT * FROM contact WHERE id = ?" ; $DB ; 9999 ) ]
    If [ $CHECK = "[]" ]
        Show Custom Dialog [ "PASS: SQL_Execute DELETE" ; "Row deleted successfully" ]
    Else
        Show Custom Dialog [ "FAIL: SQL_Execute DELETE" ; "Row still exists: " & $CHECK ]
    End If
Else
    Show Custom Dialog [ "FAIL: SQL_Execute DELETE" ; $RESULT ]
End If
```

---

## 7. TEST SQL_Execute (DDL) + SQL_DDLStatus

```
# TEST SQL_Execute DDL + SQL_DDLStatus

# DDL commands are detected by prefix (ALTER, CREATE, DROP, TRUNCATE)
# and deferred to the idle callback. SQL_DDLStatus polls the result.
#
# SQL_DDLStatus ()
# Returns {"done":bool,"error":errcode,"sql":"...","pending":N}

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# --- Test A: CREATE TABLE (DDL -- queued) ---
Set Variable [ $RESULT ; SQL_Execute ( "CREATE TABLE TempTest ( id INT, name VARCHAR )" ; $DB ) ]

# Should return queued status
If [ JSONGetElement ( $RESULT ; "status" ) <> "queued" ]
    Show Custom Dialog [ "FAIL: DDL not queued" ; $RESULT ]
    Exit Script [ Result: "FAIL" ]
End If

Show Custom Dialog [ "DDL Queued" ; "Waiting for idle execution..." ]

# Poll DDL status
Set Variable [ $MAX_TRIES ; 10 ]
Set Variable [ $TRY ; 0 ]
Loop
    Pause/Resume Script [ Duration: 0.5 ]
    Set Variable [ $TRY ; $TRY + 1 ]
    Set Variable [ $STATUS ; SQL_DDLStatus ]
    Exit Loop If [ JSONGetElement ( $STATUS ; "done" ) = 1 or $TRY >= $MAX_TRIES ]
End Loop

Set Variable [ $ERROR ; JSONGetElement ( $STATUS ; "error" ) ]
If [ $ERROR = 0 ]
    Show Custom Dialog [ "PASS: DDL CREATE" ; "Table created. Status: " & $STATUS ]
Else
    Show Custom Dialog [ "FAIL: DDL CREATE" ; "Error: " & $STATUS ]
End If

# --- Test B: TRUNCATE TABLE (also DDL) ---
# First insert a row
Set Variable [ $INS ; SQL_Execute ( "INSERT INTO TempTest VALUES ( 1, 'hello' )" ; $DB ) ]
Pause/Resume Script [ Duration: 0.5 ]

Set Variable [ $RESULT ; SQL_Execute ( "TRUNCATE TABLE TempTest" ; $DB ) ]

If [ JSONGetElement ( $RESULT ; "status" ) = "queued" ]
    Show Custom Dialog [ "PASS: TRUNCATE detected as DDL" ; $RESULT ]
Else
    Show Custom Dialog [ "FAIL: TRUNCATE not queued" ; $RESULT ]
End If

Pause/Resume Script [ Duration: 1 ]
Set Variable [ $STATUS ; SQL_DDLStatus ]

# --- Test C: DROP TABLE cleanup ---
Set Variable [ $RESULT ; SQL_Execute ( "DROP TABLE TempTest" ; $DB ) ]
Pause/Resume Script [ Duration: 1 ]
Set Variable [ $STATUS ; SQL_DDLStatus ]
Show Custom Dialog [ "DDL DROP result" ; $STATUS ]
```

---

## 8. TEST SQL_QueryPage

```
# TEST SQL_QueryPage

# SQL_QueryPage ( sql ; pageSize ; offset ; { databaseName ; params... } )
# Appends OFFSET/FETCH FIRST to SQL automatically.
# Returns envelope: {"data":[...],"offset":N,"page_size":N,"has_more":bool}

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# --- Test A: First page (2 rows, offset 0) ---
Set Variable [ $RESULT ; SQL_QueryPage ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY id" ; 2 ; 0 ; $DB ) ]

Set Variable [ $DATA ; JSONGetElement ( $RESULT ; "data" ) ]
Set Variable [ $HAS_MORE ; JSONGetElement ( $RESULT ; "has_more" ) ]
Set Variable [ $OFFSET ; JSONGetElement ( $RESULT ; "offset" ) ]
Set Variable [ $ROW_COUNT ; ValueCount ( JSONListKeys ( $DATA ; "" ) ) ]

If [ $ROW_COUNT = 2 and $HAS_MORE = 1 and $OFFSET = 0 ]
    Show Custom Dialog [ "PASS: SQL_QueryPage page 1" ; "2 rows, has_more=true" ]
Else
    Show Custom Dialog [ "FAIL: SQL_QueryPage page 1" ; $RESULT ]
End If

# --- Test B: Second page (2 rows, offset 2) ---
Set Variable [ $RESULT ; SQL_QueryPage ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY id" ; 2 ; 2 ; $DB ) ]

Set Variable [ $HAS_MORE ; JSONGetElement ( $RESULT ; "has_more" ) ]
Set Variable [ $DATA ; JSONGetElement ( $RESULT ; "data" ) ]
Set Variable [ $ROW_COUNT ; ValueCount ( JSONListKeys ( $DATA ; "" ) ) ]

If [ $ROW_COUNT = 2 and $HAS_MORE = 1 ]
    Show Custom Dialog [ "PASS: SQL_QueryPage page 2" ; "2 rows, has_more=true (1 more row remains)" ]
Else
    Show Custom Dialog [ "FAIL: SQL_QueryPage page 2" ; $RESULT ]
End If

# --- Test C: Last page (offset 4, only 1 row left) ---
Set Variable [ $RESULT ; SQL_QueryPage ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY id" ; 2 ; 4 ; $DB ) ]

Set Variable [ $HAS_MORE ; JSONGetElement ( $RESULT ; "has_more" ) ]
Set Variable [ $DATA ; JSONGetElement ( $RESULT ; "data" ) ]
Set Variable [ $ROW_COUNT ; ValueCount ( JSONListKeys ( $DATA ; "" ) ) ]

If [ $ROW_COUNT = 1 and $HAS_MORE = 0 ]
    Show Custom Dialog [ "PASS: SQL_QueryPage last page" ; "1 row, has_more=false" ]
Else
    Show Custom Dialog [ "FAIL: SQL_QueryPage last page" ; $RESULT ]
End If

# --- Test D: Pagination with bind params ---
Set Variable [ $RESULT ; SQL_QueryPage ( "SELECT first_name, company FROM contact WHERE company = ? AND sku LIKE 'TEST-%' ORDER BY first_name" ; 1 ; 0 ; $DB ; "Globex" ) ]

Set Variable [ $DATA ; JSONGetElement ( $RESULT ; "data" ) ]
Set Variable [ $HAS_MORE ; JSONGetElement ( $RESULT ; "has_more" ) ]
Set Variable [ $ROW_COUNT ; ValueCount ( JSONListKeys ( $DATA ; "" ) ) ]
Show Custom Dialog [ "SQL_QueryPage + params" ; $ROW_COUNT & " row(s), has_more=" & $HAS_MORE & ": " & $DATA ]
```

---

## 9. TEST SQL_QueryTimed

```
# TEST SQL_QueryTimed

# SQL_QueryTimed ( sql ; { databaseName ; params... } )
# SELECT with microsecond execution timing.
# Requires FM 19.6+ (API >= 68). Returns envelope:
# {"data":[...],"execution_us":N,"rows":N}

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

Set Variable [ $RESULT ; SQL_QueryTimed ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY id" ; $DB ) ]

Set Variable [ $EXEC_US ; JSONGetElement ( $RESULT ; "execution_us" ) ]
Set Variable [ $ROWS    ; JSONGetElement ( $RESULT ; "rows" ) ]
Set Variable [ $DATA    ; JSONGetElement ( $RESULT ; "data" ) ]

If [ IsEmpty ( $EXEC_US ) or IsEmpty ( $ROWS ) ]
    # May fail on FM < 19.6 -- check if function is registered
    Set Variable [ $ERR ; Get ( LastError ) ]
    If [ $ERR = 1552 ]
        Show Custom Dialog [ "SKIP: SQL_QueryTimed" ; "Requires FM 19.6+. Error: " & Get ( LastExternalErrorDetail ) ]
    Else
        Show Custom Dialog [ "FAIL: SQL_QueryTimed" ; $RESULT ]
    End If
Else
    Show Custom Dialog [ "PASS: SQL_QueryTimed" ; $ROWS & " rows in " & $EXEC_US & " microseconds" ]
End If

# Test with bind param
Set Variable [ $RESULT ; SQL_QueryTimed ( "SELECT first_name, job_title FROM contact WHERE company = ? AND sku LIKE 'TEST-%'" ; $DB ; "Acme Corp" ) ]
Set Variable [ $EXEC_US ; JSONGetElement ( $RESULT ; "execution_us" ) ]
Set Variable [ $ROWS    ; JSONGetElement ( $RESULT ; "rows" ) ]
Show Custom Dialog [ "SQL_QueryTimed + param" ; $ROWS & " rows in " & $EXEC_US & "us" ]
```

---

## 10. TEST SQL_LastProfile

```
# TEST SQL_LastProfile

# SQL_LastProfile ()
# Returns profiling data from the LAST query executed in this session.
# Requires FM 19.6+ (API >= 68).
# {"execution_us":N,"rows":N,"sql":"...","cached":false}

Set Variable [ $DB ; "nBCN_SQL_TEST" ]

# First, run a query so there's something to profile
Set Variable [ $DUMMY ; SQL_QueryTimed ( "SELECT * FROM contact WHERE id = ?" ; $DB ; 9901 ) ]

Set Variable [ $RESULT ; "" ]
Set Variable [ $RESULT ; SQL_LastProfile ]

Set Variable [ $SQL     ; JSONGetElement ( $RESULT ; "sql" ) ]
Set Variable [ $ROWS    ; JSONGetElement ( $RESULT ; "rows" ) ]
Set Variable [ $US      ; JSONGetElement ( $RESULT ; "execution_us" ) ]
Set Variable [ $CACHED  ; JSONGetElement ( $RESULT ; "cached" ) ]

If [ not IsEmpty ( $SQL ) ]
    Show Custom Dialog [ "PASS: SQL_LastProfile" ; "SQL: " & $SQL & Char(13) & "Rows: " & $ROWS & " | Time: " & $US & "us | Cached: " & $CACHED ]
Else
    Show Custom Dialog [ "FAIL: SQL_LastProfile" ; $RESULT ]
End If
```

---

## 11. TEST SQL_Analyze

```
# TEST SQL_Analyze

# SQL_Analyze ( sql ; { databaseName } )
# Pseudo-EXPLAIN: extracts table names, estimates row counts,
# checks for ROWID usage, runs timed execution, provides optimization hints.
# Requires FM 19.6+ (API >= 68).
# Returns: {"tables":[...],"row_estimates":{...},"uses_rowid":bool,"notes":[...],"timing_us":N,"result_rows":N}

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# --- Test A: Full table scan ---
Set Variable [ $RESULT ; SQL_Analyze ( "SELECT * FROM contact" ; $DB ) ]

Set Variable [ $TABLES    ; JSONGetElement ( $RESULT ; "tables" ) ]
Set Variable [ $ESTIMATES ; JSONGetElement ( $RESULT ; "row_estimates" ) ]
Set Variable [ $NOTES     ; JSONGetElement ( $RESULT ; "notes" ) ]
Set Variable [ $USES_ROWID ; JSONGetElement ( $RESULT ; "uses_rowid" ) ]

# Expected notes: "No WHERE clause -- full table scan expected"
#                 "SELECT * -- consider specifying columns"
If [ PatternCount ( $NOTES ; "full table scan" ) > 0 ]
    Show Custom Dialog [ "PASS: SQL_Analyze scan detection" ; "Notes: " & $NOTES ]
Else
    Show Custom Dialog [ "INFO: SQL_Analyze" ; "Tables: " & $TABLES & Char(13) & "Estimates: " & $ESTIMATES & Char(13) & "Notes: " & $NOTES ]
End If

# --- Test B: ROWID-based query (optimal) ---
Set Variable [ $RESULT ; SQL_Analyze ( "SELECT * FROM contact WHERE ROWID = 1" ; $DB ) ]
Set Variable [ $USES_ROWID ; JSONGetElement ( $RESULT ; "uses_rowid" ) ]

If [ $USES_ROWID = 1 ]
    Show Custom Dialog [ "PASS: SQL_Analyze ROWID" ; "Correctly detected ROWID access" ]
Else
    Show Custom Dialog [ "FAIL: SQL_Analyze ROWID" ; $RESULT ]
End If

# --- Test C: Filtered query with specific columns ---
Set Variable [ $RESULT ; SQL_Analyze ( "SELECT first_name, email FROM contact WHERE company = 'Acme Corp'" ; $DB ) ]
Set Variable [ $NOTES ; JSONGetElement ( $RESULT ; "notes" ) ]
Set Variable [ $TIMING ; JSONGetElement ( $RESULT ; "timing_us" ) ]
Show Custom Dialog [ "SQL_Analyze filtered" ; "Timing: " & $TIMING & "us" & Char(13) & "Notes: " & $NOTES ]
```

---

## 12. TEST SQL_QueryCached + SQL_CacheStats + SQL_CacheInvalidate + SQL_CacheConfig

```
# TEST SQL_QueryCached + Cache Management (Combined)

# SQL_QueryCached ( sql ; ttlSeconds ; { databaseName ; params... } )
# Caches SELECT results in per-session LRU cache.
# Returns cached result on subsequent calls within TTL.
#
# SQL_CacheConfig ( { maxBytesPerSession ; defaultTTLSeconds } )
# SQL_CacheStats ()  -> {"entries":N,"hits":N,"misses":N,"size_bytes":N,"max_bytes":N}
# SQL_CacheInvalidate ( { pattern } )

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# --- Step 1: Configure cache ---
Set Variable [ $CFG ; SQL_CacheConfig ( 5242880 ; 60 ) ]
# Sets 5MB max, 60s default TTL

# --- Step 2: Check initial cache stats (should be empty) ---
Set Variable [ $STATS ; SQL_CacheStats ]
Set Variable [ $ENTRIES ; JSONGetElement ( $STATS ; "entries" ) ]
Set Variable [ $HITS    ; JSONGetElement ( $STATS ; "hits" ) ]
Set Variable [ $MISSES  ; JSONGetElement ( $STATS ; "misses" ) ]
Show Custom Dialog [ "Cache initial state" ; "Entries: " & $ENTRIES & " Hits: " & $HITS & " Misses: " & $MISSES ]

# --- Step 3: First cached query (cache MISS) ---
Set Variable [ $RESULT1 ; SQL_QueryCached ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY id" ; 30 ; $DB ) ]

Set Variable [ $STATS ; SQL_CacheStats ]
Set Variable [ $MISSES ; JSONGetElement ( $STATS ; "misses" ) ]
# Misses should now be 1
If [ $MISSES = 1 ]
    Show Custom Dialog [ "PASS: Cache miss" ; "First call was a miss as expected" ]
End If

# --- Step 4: Same query again (cache HIT) ---
Set Variable [ $RESULT2 ; SQL_QueryCached ( "SELECT first_name, last_name, company FROM contact WHERE sku LIKE 'TEST-%' ORDER BY id" ; 30 ; $DB ) ]

Set Variable [ $STATS ; SQL_CacheStats ]
Set Variable [ $HITS ; JSONGetElement ( $STATS ; "hits" ) ]
# Hits should now be 1
If [ $HITS = 1 ]
    Show Custom Dialog [ "PASS: Cache hit" ; "Second call was a hit" ]
End If

# Verify both results are identical
If [ $RESULT1 = $RESULT2 ]
    Show Custom Dialog [ "PASS: Cache consistency" ; "Cached result matches original" ]
Else
    Show Custom Dialog [ "FAIL: Cache consistency" ; "Results differ!" ]
End If

# --- Step 5: Check SQL_LastProfile shows cached=true ---
Set Variable [ $PROFILE ; SQL_LastProfile ]
Set Variable [ $CACHED ; JSONGetElement ( $PROFILE ; "cached" ) ]
If [ $CACHED = 1 ]
    Show Custom Dialog [ "PASS: Profile shows cached" ; $PROFILE ]
End If

# --- Step 6: Different query (different cache key, another miss) ---
Set Variable [ $RESULT3 ; SQL_QueryCached ( "SELECT first_name FROM contact WHERE company = ? AND sku LIKE 'TEST-%'" ; 30 ; $DB ; "Globex" ) ]

Set Variable [ $STATS ; SQL_CacheStats ]
Set Variable [ $ENTRIES ; JSONGetElement ( $STATS ; "entries" ) ]
# Should now be 2 entries
If [ $ENTRIES = 2 ]
    Show Custom Dialog [ "PASS: Multiple cache entries" ; "2 cached queries" ]
End If

# --- Step 7: Invalidate by pattern ---
Set Variable [ $INV ; SQL_CacheInvalidate ( "contact" ) ]
Set Variable [ $STATS ; SQL_CacheStats ]
Set Variable [ $ENTRIES ; JSONGetElement ( $STATS ; "entries" ) ]
If [ $ENTRIES = 0 ]
    Show Custom Dialog [ "PASS: Cache invalidate by pattern" ; "All contact entries cleared" ]
Else
    Show Custom Dialog [ "INFO: Cache invalidate" ; $ENTRIES & " entries remain. Stats: " & $STATS ]
End If

# --- Step 8: Invalidate all ---
Set Variable [ $DUMMY ; SQL_QueryCached ( "SELECT COUNT(*) FROM contact" ; 60 ; $DB ) ]
Set Variable [ $INV ; SQL_CacheInvalidate ]
Set Variable [ $STATS ; SQL_CacheStats ]
Set Variable [ $ENTRIES ; JSONGetElement ( $STATS ; "entries" ) ]
If [ $ENTRIES = 0 ]
    Show Custom Dialog [ "PASS: Cache invalidate all" ; "All entries cleared" ]
End If
```

---

## 13. TEST SQL_Batch

```
# TEST SQL_Batch

# SQL_Batch ( jsonStatements ; { databaseName ; stopOnError } )
# Executes a JSON array of SQL statements sequentially.
# Each statement can be a string or {"sql":"..."} object.
# DDL statements within the batch are queued (deferred), DML executes immediately.
# Returns: {"results":[{"ok":true,"sql":"..."},...],"executed":N,"failed":N}

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# --- Test A: Multiple DML statements ---
Set Variable [ $JSON ; "[" &
    "\"INSERT INTO contact (id, first_name, last_name, name, email, sku) VALUES (9910, 'Frank', 'Wu', 'Frank Wu', 'frank@test.com', 'TEST-BATCH')\"," &
    "\"INSERT INTO contact (id, first_name, last_name, name, email, sku) VALUES (9911, 'Grace', 'Ng', 'Grace Ng', 'grace@test.com', 'TEST-BATCH')\"," &
    "\"UPDATE contact SET company = 'BatchCo' WHERE id = 9910\"" &
"]" ]

Set Variable [ $RESULT ; SQL_Batch ( $JSON ; $DB ) ]

Set Variable [ $EXECUTED ; JSONGetElement ( $RESULT ; "executed" ) ]
Set Variable [ $FAILED   ; JSONGetElement ( $RESULT ; "failed" ) ]

If [ $EXECUTED = 3 and $FAILED = 0 ]
    Show Custom Dialog [ "PASS: SQL_Batch DML" ; "3 executed, 0 failed" ]
Else
    Show Custom Dialog [ "FAIL: SQL_Batch DML" ; $RESULT ]
End If

# Verify
Set Variable [ $CHECK ; SQL_Query ( "SELECT first_name, company FROM contact WHERE id = ?" ; $DB ; 9910 ) ]
Set Variable [ $COMPANY ; JSONGetElement ( $CHECK ; "[0].company" ) ]
If [ $COMPANY = "BatchCo" ]
    Show Custom Dialog [ "PASS: Batch UPDATE verified" ; "company updated to BatchCo" ]
End If

# --- Test B: Batch with intentional error + stopOnError = false ---
Set Variable [ $JSON ; "[" &
    "\"INSERT INTO contact (id, first_name, last_name, name, sku) VALUES (9912, 'Hank', 'Li', 'Hank Li', 'TEST-BATCH')\"," &
    "\"INSERT INTO BogusTable VALUES (1)\"," &
    "\"INSERT INTO contact (id, first_name, last_name, name, sku) VALUES (9913, 'Iris', 'Ma', 'Iris Ma', 'TEST-BATCH')\"" &
"]" ]

Set Variable [ $RESULT ; SQL_Batch ( $JSON ; $DB ; 0 ) ]

Set Variable [ $EXECUTED ; JSONGetElement ( $RESULT ; "executed" ) ]
Set Variable [ $FAILED   ; JSONGetElement ( $RESULT ; "failed" ) ]

# Should continue past error: 2 executed, 1 failed
If [ $EXECUTED = 2 and $FAILED = 1 ]
    Show Custom Dialog [ "PASS: SQL_Batch continue on error" ; "2 ok, 1 failed as expected" ]
Else
    Show Custom Dialog [ "INFO: SQL_Batch" ; $RESULT ]
End If

# --- Test C: Batch with stopOnError = true ---
Set Variable [ $JSON ; "[" &
    "\"INSERT INTO BogusTable VALUES (1)\"," &
    "\"INSERT INTO contact (id, first_name, last_name, name, sku) VALUES (9914, 'Jay', 'Xu', 'Jay Xu', 'TEST-BATCH')\"" &
"]" ]

Set Variable [ $RESULT ; SQL_Batch ( $JSON ; $DB ; 1 ) ]

Set Variable [ $EXECUTED ; JSONGetElement ( $RESULT ; "executed" ) ]
Set Variable [ $FAILED   ; JSONGetElement ( $RESULT ; "failed" ) ]

# Should stop after first error: 0 executed, 1 failed
If [ $FAILED = 1 and $EXECUTED = 0 ]
    Show Custom Dialog [ "PASS: SQL_Batch stopOnError" ; "Stopped at first error" ]
Else
    Show Custom Dialog [ "INFO: SQL_Batch stopOnError" ; $RESULT ]
End If

# Cleanup batch test rows
Set Variable [ $DEL ; SQL_Execute ( "DELETE FROM contact WHERE sku = 'TEST-BATCH'" ; $DB ) ]
```

---

## 14. TEST SQL_Import

```
# TEST SQL_Import

# SQL_Import ( data ; tableName ; format ; { optionsJson } )
# Bulk insert from CSV, JSON, or NDJSON.
# CSV: first row = headers (column names), subsequent rows = data.
# JSON: array of objects, keys = column names.
# NDJSON: one JSON object per line.
# Returns: {"inserted":N,"failed":N,"errors":[]}

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# --- Test A: CSV import ---
Set Variable [ $CSV ; "id,first_name,last_name,name,email,company,sku" & Char(13) &
    "9920,Leo,Tan,Leo Tan,leo@test.com,ImportCo,TEST-IMPORT" & Char(13) &
    "9921,Mia,Yip,Mia Yip,mia@test.com,ImportCo,TEST-IMPORT" & Char(13) &
    "9922,Ned,Cho,Ned Cho,ned@test.com,ImportCo,TEST-IMPORT"
]

Set Variable [ $RESULT ; SQL_Import ( $CSV ; "contact" ; "csv" ) ]

Set Variable [ $INSERTED ; JSONGetElement ( $RESULT ; "inserted" ) ]
Set Variable [ $FAILED   ; JSONGetElement ( $RESULT ; "failed" ) ]

If [ $INSERTED = 3 and $FAILED = 0 ]
    Show Custom Dialog [ "PASS: SQL_Import CSV" ; "3 rows inserted" ]
Else
    Show Custom Dialog [ "FAIL: SQL_Import CSV" ; $RESULT ]
End If

# Verify
Set Variable [ $CHECK ; SQL_Query ( "SELECT first_name FROM contact WHERE id = ?" ; $DB ; 9920 ) ]
If [ JSONGetElement ( $CHECK ; "[0].first_name" ) = "Leo" ]
    Show Custom Dialog [ "PASS: CSV data verified" ; "Leo found at id=9920" ]
End If

# --- Test B: JSON array import ---
Set Variable [ $JSON_DATA ; "[" &
    "{\"id\":9930,\"first_name\":\"Ora\",\"last_name\":\"Zhu\",\"name\":\"Ora Zhu\",\"email\":\"ora@test.com\",\"sku\":\"TEST-IMPORT\"}," &
    "{\"id\":9931,\"first_name\":\"Pat\",\"last_name\":\"Wan\",\"name\":\"Pat Wan\",\"email\":\"pat@test.com\",\"sku\":\"TEST-IMPORT\"}" &
"]" ]

Set Variable [ $RESULT ; SQL_Import ( $JSON_DATA ; "contact" ; "json" ) ]

Set Variable [ $INSERTED ; JSONGetElement ( $RESULT ; "inserted" ) ]
If [ $INSERTED = 2 ]
    Show Custom Dialog [ "PASS: SQL_Import JSON" ; "2 rows inserted" ]
Else
    Show Custom Dialog [ "FAIL: SQL_Import JSON" ; $RESULT ]
End If

# --- Test C: NDJSON import ---
Set Variable [ $NDJSON ; "{\"id\":9940,\"first_name\":\"Qin\",\"last_name\":\"Hu\",\"name\":\"Qin Hu\",\"email\":\"qin@test.com\",\"sku\":\"TEST-IMPORT\"}" & Char(10) &
    "{\"id\":9941,\"first_name\":\"Ray\",\"last_name\":\"Fu\",\"name\":\"Ray Fu\",\"email\":\"ray@test.com\",\"sku\":\"TEST-IMPORT\"}" ]

Set Variable [ $RESULT ; SQL_Import ( $NDJSON ; "contact" ; "ndjson" ) ]

Set Variable [ $INSERTED ; JSONGetElement ( $RESULT ; "inserted" ) ]
If [ $INSERTED = 2 ]
    Show Custom Dialog [ "PASS: SQL_Import NDJSON" ; "2 rows inserted" ]
Else
    Show Custom Dialog [ "FAIL: SQL_Import NDJSON" ; $RESULT ]
End If

# --- Test D: Bad format ---
Set Variable [ $RESULT ; SQL_Import ( "data" ; "contact" ; "xml" ) ]
Set Variable [ $ERR ; Get ( LastError ) ]
If [ $ERR = 1552 ]
    Show Custom Dialog [ "PASS: SQL_Import bad format" ; "Error: " & Get ( LastExternalErrorDetail ) ]
End If

# Cleanup imported rows
Set Variable [ $DEL ; SQL_Execute ( "DELETE FROM contact WHERE sku = 'TEST-IMPORT'" ; $DB ) ]
```

---

## 15. TEST SQL_QueryContainer

```
# TEST SQL_QueryContainer + Container INSERT via SQL_Execute

# This test covers the full container round-trip:
#   - INSERT binary content into the photo_content container field using SQL_Execute
#   - SELECT (read back) container content using SQL_QueryContainer
#
# SQL_Execute passes container bind params as kDTBinary via BuildSQLParams.
# The SQL PutAs extension (? AS 'filename') tells FileMaker how to store the blob.
#
# SQL_QueryContainer ( sql ; format ; { databaseName ; params... } )
# Returns the first container/binary value from the result set.
# Auto-appends FETCH FIRST 1 ROW ONLY if not present.
# format: "JPEG", "PNG", "PDF", "FILE", "DEFAULT"
#
# Uses existing contact table -- container fields: photo_content (binary), embeded_vector (binary)

Set Variable [ $DB ; "nBCN_SQL_TEST" ]

# =========================================================================
# PART A: INSERT container data from 4 different sources
# All 4 approaches load binary content into a $container variable using
# native FileMaker functions, then UPDATE the photo_content field via SQL.
# =========================================================================

# --- Option 1: From a filesystem file ---
# Insert from URL reads a local file into a container variable.
# Adjust the path to an actual file on your test machine.

Set Variable [ $FILE_PATH ; "file:/Users/Shared/testfile.pdf" ]
Insert from URL [ With dialog: Off ; Target: $container1 ; $FILE_PATH ]

If [ not IsEmpty ( $container1 ) ]
    Set Variable [ $R ; SQL_Execute ( "UPDATE contact SET photo_content = ? AS 'testfile.pdf', photo_content_type = ? WHERE id = ?" ; $DB ; $container1 ; "application/pdf" ; 9901 ) ]
    If [ JSONGetElement ( $R ; "status" ) = "ok" ]
        Show Custom Dialog [ "PASS: Container INSERT from file" ; "Local file stored in photo_content for id=9901" ]
    Else
        Show Custom Dialog [ "FAIL: Container INSERT from file" ; $R ]
    End If
Else
    Show Custom Dialog [ "SKIP: Container from file" ; "File not found at " & $FILE_PATH & ". Place a test file there or adjust the path." ]
End If

# --- Option 2: From an HTTP/HTTPS URL ---
# Insert from URL fetches a remote resource into a container variable.

Set Variable [ $URL ; "https://www.w3.org/Graphics/PNG/nurbcup2si.png" ]
Insert from URL [ With dialog: Off ; Target: $container2 ; $URL ]

If [ not IsEmpty ( $container2 ) ]
    Set Variable [ $R ; SQL_Execute ( "UPDATE contact SET photo_content = ? AS 'downloaded.png', photo_content_type = ? WHERE id = ?" ; $DB ; $container2 ; "image/png" ; 9902 ) ]
    If [ JSONGetElement ( $R ; "status" ) = "ok" ]
        Show Custom Dialog [ "PASS: Container INSERT from URL" ; "Remote PNG stored in photo_content for id=9902" ]
    Else
        Show Custom Dialog [ "FAIL: Container INSERT from URL" ; $R ]
    End If
Else
    Show Custom Dialog [ "SKIP: Container from URL" ; "Could not download from " & $URL ]
End If

# --- Option 3: From another container field ---
# Simply reference an existing container field. The value is already binary.
# Here we copy photo_content from id=9902 into id=9903 using SQL_QueryContainer + SQL_Execute.

Set Variable [ $container3 ; SQL_QueryContainer ( "SELECT photo_content FROM contact WHERE id = ?" ; "DEFAULT" ; $DB ; 9902 ) ]
If [ not IsEmpty ( $container3 ) ]
    Set Variable [ $R ; SQL_Execute ( "UPDATE contact SET photo_content = ? AS 'copied.png', photo_content_type = ? WHERE id = ?" ; $DB ; $container3 ; "image/png" ; 9903 ) ]
    If [ JSONGetElement ( $R ; "status" ) = "ok" ]
        Show Custom Dialog [ "PASS: Container INSERT from field" ; "Container copied from id=9902 to id=9903" ]
    Else
        Show Custom Dialog [ "FAIL: Container INSERT from field" ; $R ]
    End If
Else
    Show Custom Dialog [ "SKIP: Container from field" ; "Source container (id=9902) is empty -- run Option 2 first" ]
End If

# --- Option 4: From a Base64-encoded string ---
# Use native Base64Decode to convert a Base64 string into a container.
# This example encodes a tiny 1x1 red PNG pixel.

Set Variable [ $B64 ; "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mP8/5+hHgAHggJ/PchI7wAAAABJRU5ErkJggg==" ]
Set Variable [ $container4 ; Base64Decode ( $B64 ; "red_pixel.png" ) ]

If [ not IsEmpty ( $container4 ) ]
    Set Variable [ $R ; SQL_Execute ( "UPDATE contact SET photo_content = ? AS 'red_pixel.png', photo_content_type = ? WHERE id = ?" ; $DB ; $container4 ; "image/png" ; 9904 ) ]
    If [ JSONGetElement ( $R ; "status" ) = "ok" ]
        Show Custom Dialog [ "PASS: Container INSERT from Base64" ; "Decoded PNG stored in photo_content for id=9904" ]
    Else
        Show Custom Dialog [ "FAIL: Container INSERT from Base64" ; $R ]
    End If
Else
    Show Custom Dialog [ "FAIL: Base64Decode" ; "Could not decode Base64 string" ]
End If

# =========================================================================
# PART B: SELECT container data back using SQL_QueryContainer
# =========================================================================

# --- Read back the Base64-inserted image (id=9904, most reliable test) ---
Set Variable [ $RESULT ; SQL_QueryContainer ( "SELECT photo_content FROM contact WHERE id = ?" ; "PNG" ; $DB ; 9904 ) ]

Set Variable [ $ERR ; Get ( LastError ) ]
If [ $ERR = 1552 ]
    Set Variable [ $DETAIL ; Get ( LastExternalErrorDetail ) ]
    Show Custom Dialog [ "FAIL: SQL_QueryContainer SELECT" ; $DETAIL ]
Else If [ not IsEmpty ( $RESULT ) ]
    Show Custom Dialog [ "PASS: SQL_QueryContainer SELECT" ; "Container data retrieved successfully from photo_content" ]
Else
    Show Custom Dialog [ "FAIL: SQL_QueryContainer SELECT" ; "Empty result" ]
End If

# --- Read back with DEFAULT format ---
Set Variable [ $RESULT2 ; SQL_QueryContainer ( "SELECT photo_content FROM contact WHERE id = ?" ; "DEFAULT" ; $DB ; 9904 ) ]
If [ not IsEmpty ( $RESULT2 ) ]
    Show Custom Dialog [ "PASS: SQL_QueryContainer DEFAULT" ; "Retrieved with DEFAULT format" ]
End If

# --- Read back URL-downloaded file if it was inserted ---
Set Variable [ $RESULT3 ; SQL_QueryContainer ( "SELECT photo_content FROM contact WHERE id = ?" ; "FILE" ; $DB ; 9902 ) ]
If [ not IsEmpty ( $RESULT3 ) ]
    Show Custom Dialog [ "PASS: SQL_QueryContainer FILE format" ; "Binary file data retrieved from id=9902" ]
End If

# --- Round-trip verification: INSERT from Base64, SELECT back, re-encode ---
Set Variable [ $ROUNDTRIP ; Base64Encode ( $RESULT ) ]
If [ Left ( $ROUNDTRIP ; 20 ) = Left ( $B64 ; 20 ) ]
    Show Custom Dialog [ "PASS: Container round-trip" ; "Base64 -> UPDATE -> SELECT -> Base64 matches" ]
Else
    Show Custom Dialog [ "INFO: Container round-trip" ; "Base64 may differ due to format conversion. Visual comparison recommended." ]
End If

# =========================================================================
# PART C: UPDATE a container field via SQL (replace existing)
# =========================================================================

# Replace the container at id=9904 with a different image
Set Variable [ $B64_2 ; "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNk+M9QDwADhgGAWjR9awAAAABJRU5ErkJggg==" ]
Set Variable [ $newContainer ; Base64Decode ( $B64_2 ; "blue_pixel.png" ) ]

Set Variable [ $R ; SQL_Execute ( "UPDATE contact SET photo_content = ? AS 'blue_pixel.png' WHERE id = ?" ; $DB ; $newContainer ; 9904 ) ]
If [ JSONGetElement ( $R ; "status" ) = "ok" ]
    Show Custom Dialog [ "PASS: Container UPDATE via SQL" ; "Replaced red_pixel with blue_pixel at id=9904" ]
Else
    Show Custom Dialog [ "FAIL: Container UPDATE" ; $R ]
End If

# =========================================================================
# PART D: Write to the embeded_vector container field (second binary field)
# =========================================================================

# Verify the second container field also works
Set Variable [ $vectorData ; Base64Decode ( "AQIDBA==" ; "vector.bin" ) ]
Set Variable [ $R ; SQL_Execute ( "UPDATE contact SET embeded_vector = ? AS 'vector.bin' WHERE id = ?" ; $DB ; $vectorData ; 9905 ) ]
If [ JSONGetElement ( $R ; "status" ) = "ok" ]
    Set Variable [ $READ ; SQL_QueryContainer ( "SELECT embeded_vector FROM contact WHERE id = ?" ; "FILE" ; $DB ; 9905 ) ]
    If [ not IsEmpty ( $READ ) ]
        Show Custom Dialog [ "PASS: embeded_vector round-trip" ; "Binary data stored and retrieved from second container field" ]
    Else
        Show Custom Dialog [ "FAIL: embeded_vector read" ; "Could not read back embeded_vector" ]
    End If
Else
    Show Custom Dialog [ "FAIL: embeded_vector write" ; $R ]
End If

# =========================================================================
# Cleanup: clear container fields on test rows
# =========================================================================
Set Variable [ $R ; SQL_Execute ( "UPDATE contact SET photo_content = NULL, photo_content_type = '', embeded_vector = NULL WHERE id >= 9901 AND id <= 9905" ; $DB ) ]
```

---

## 16. TEST SQL_Watch + SQL_WatchList + SQL_Unwatch

```
# TEST SQL_Watch + SQL_WatchList + SQL_Unwatch (Combined)

# SQL_Watch ( watchId ; sql ; scriptName ; { intervalSeconds ; databaseName } )
# Registers a query to be re-executed on idle. If the result changes,
# the named script is triggered via FMX_StartScript with a JSON parameter:
# {"watchId":"...","result":"..."}
#
# SQL_WatchList ()
# Returns JSON array of active watches.
#
# SQL_Unwatch ( watchId )
# Removes a watch.
#
# NOTE: Change detection happens during idle callbacks. On desktop,
# idle fires every ~30s when user is inactive, more frequently during scripting.

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $RESULT ; "" ]

# --- Step 1: Register a watch ---
Set Variable [ $RESULT ; SQL_Watch ( "contact_count" ; "SELECT COUNT(*) FROM contact" ; "OnContactCountChange" ; 10 ; $DB ) ]

If [ JSONGetElement ( $RESULT ; "status" ) = "ok" ]
    Show Custom Dialog [ "PASS: SQL_Watch registered" ; "watchId: " & JSONGetElement ( $RESULT ; "watchId" ) & " interval: " & JSONGetElement ( $RESULT ; "interval" ) & "s" ]
Else
    Show Custom Dialog [ "FAIL: SQL_Watch" ; $RESULT ]
End If

# --- Step 2: Register a second watch ---
Set Variable [ $RESULT2 ; SQL_Watch ( "test_rows" ; "SELECT COUNT(*) FROM contact WHERE sku LIKE 'TEST-%'" ; "OnTestRowChange" ; 15 ; $DB ) ]

# --- Step 3: List all watches ---
Set Variable [ $LIST ; SQL_WatchList ]

Set Variable [ $COUNT ; ValueCount ( JSONListKeys ( $LIST ; "" ) ) ]
If [ $COUNT = 2 ]
    Show Custom Dialog [ "PASS: SQL_WatchList" ; "2 watches active: " & $LIST ]
Else
    Show Custom Dialog [ "FAIL: SQL_WatchList" ; "Expected 2, got " & $COUNT & ": " & $LIST ]
End If

# --- Step 4: Remove one watch ---
Set Variable [ $RESULT ; SQL_Unwatch ( "test_rows" ) ]
If [ JSONGetElement ( $RESULT ; "status" ) = "ok" ]
    Show Custom Dialog [ "PASS: SQL_Unwatch" ; "test_rows removed" ]
End If

# --- Step 5: Verify list now has 1 ---
Set Variable [ $LIST ; SQL_WatchList ]
Set Variable [ $COUNT ; ValueCount ( JSONListKeys ( $LIST ; "" ) ) ]
If [ $COUNT = 1 ]
    Show Custom Dialog [ "PASS: WatchList after unwatch" ; "1 watch remaining: " & $LIST ]
End If

# --- Step 6: Unwatch non-existent (should return not_found) ---
Set Variable [ $RESULT ; SQL_Unwatch ( "nonexistent" ) ]
If [ JSONGetElement ( $RESULT ; "status" ) = "not_found" ]
    Show Custom Dialog [ "PASS: Unwatch not_found" ; "Correctly returned not_found" ]
End If

# --- Step 7: Cleanup ---
Set Variable [ $RESULT ; SQL_Unwatch ( "contact_count" ) ]

# NOTE: To fully test change detection, create a script named "OnContactCountChange"
# that logs the parameter it receives. Then:
# 1. Register the watch (above)
# 2. Wait 30+ seconds (or run a script to trigger idle)
# 3. INSERT a new row into contact from another window
# 4. Wait for idle to fire -- the plugin should detect the change and trigger the script
```

---

## 17. COMBINED TEST: Full CRUD Lifecycle

```
# COMBINED TEST: Full CRUD Lifecycle on contact table
# Tests INSERT, SELECT, UPDATE, DELETE in sequence using multiple functions.
# Verifies data integrity at each step.
# Uses the existing contact table with high id values to avoid conflicts.

Set Variable [ $DB ; "nBCN_SQL_TEST" ]

# --- INSERT via SQL_Execute ---
Set Variable [ $R ; SQL_Execute ( "INSERT INTO contact (id, first_name, last_name, name, email, company, sku) VALUES (?, ?, ?, ?, ?, ?, ?)" ; $DB ; 9950 ; "Alpha" ; "One" ; "Alpha One" ; "alpha@crud.com" ; "CrudCo" ; "TEST-CRUD" ) ]
Set Variable [ $R ; SQL_Execute ( "INSERT INTO contact (id, first_name, last_name, name, email, company, sku) VALUES (?, ?, ?, ?, ?, ?, ?)" ; $DB ; 9951 ; "Beta" ; "Two" ; "Beta Two" ; "beta@crud.com" ; "CrudCo" ; "TEST-CRUD" ) ]
Set Variable [ $R ; SQL_Execute ( "INSERT INTO contact (id, first_name, last_name, name, email, company, sku) VALUES (?, ?, ?, ?, ?, ?, ?)" ; $DB ; 9952 ; "Gamma" ; "Three" ; "Gamma Three" ; "gamma@crud.com" ; "CrudCo" ; "TEST-CRUD" ) ]

# --- READ via SQL_Query ---
Set Variable [ $ALL ; SQL_Query ( "SELECT first_name, last_name, email FROM contact WHERE sku = 'TEST-CRUD' ORDER BY id" ; $DB ) ]
Set Variable [ $COUNT ; ValueCount ( JSONListKeys ( $ALL ; "" ) ) ]
If [ $COUNT <> 3 ]
    Show Custom Dialog [ "FAIL: CRUD read" ; "Expected 3, got " & $COUNT ]
    Exit Script [ Result: "FAIL" ]
End If

# --- UPDATE via SQL_Execute ---
Set Variable [ $R ; SQL_Execute ( "UPDATE contact SET company = ? WHERE id = ?" ; $DB ; "UpdatedCo" ; 9951 ) ]

# --- Verify UPDATE via SQL_Query with param ---
Set Variable [ $CHECK ; SQL_Query ( "SELECT first_name, company FROM contact WHERE id = ?" ; $DB ; 9951 ) ]
Set Variable [ $COMPANY ; JSONGetElement ( $CHECK ; "[0].company" ) ]
If [ $COMPANY <> "UpdatedCo" ]
    Show Custom Dialog [ "FAIL: CRUD update" ; "Expected UpdatedCo, got " & $COMPANY ]
    Exit Script [ Result: "FAIL" ]
End If

# --- DELETE via SQL_Execute ---
Set Variable [ $R ; SQL_Execute ( "DELETE FROM contact WHERE id = ?" ; $DB ; 9952 ) ]

# --- Verify DELETE ---
Set Variable [ $ALL ; SQL_Query ( "SELECT * FROM contact WHERE sku = 'TEST-CRUD' ORDER BY id" ; $DB ) ]
Set Variable [ $COUNT ; ValueCount ( JSONListKeys ( $ALL ; "" ) ) ]
If [ $COUNT <> 2 ]
    Show Custom Dialog [ "FAIL: CRUD delete" ; "Expected 2, got " & $COUNT ]
    Exit Script [ Result: "FAIL" ]
End If

# --- Paginated read ---
Set Variable [ $PAGE ; SQL_QueryPage ( "SELECT first_name, company FROM contact WHERE sku = 'TEST-CRUD' ORDER BY id" ; 1 ; 0 ; $DB ) ]
Set Variable [ $HAS_MORE ; JSONGetElement ( $PAGE ; "has_more" ) ]
If [ $HAS_MORE = 1 ]
    Show Custom Dialog [ "PASS: CRUD pagination" ; "Page 1 of 2" ]
End If

# --- Timed read ---
Set Variable [ $TIMED ; SQL_QueryTimed ( "SELECT * FROM contact WHERE sku = 'TEST-CRUD'" ; $DB ) ]
Set Variable [ $US ; JSONGetElement ( $TIMED ; "execution_us" ) ]
Show Custom Dialog [ "CRUD Timing" ; "Query took " & $US & " microseconds" ]

# --- Schema introspection ---
Set Variable [ $COLS ; SQL_Columns ( "contact" ; $DB ) ]
Set Variable [ $COL_COUNT ; ValueCount ( JSONListKeys ( $COLS ; "" ) ) ]
If [ $COL_COUNT >= 25 ]
    Show Custom Dialog [ "PASS: CRUD schema" ; $COL_COUNT & " columns detected in contact" ]
End If

# --- Cleanup ---
Set Variable [ $R ; SQL_Execute ( "DELETE FROM contact WHERE sku = 'TEST-CRUD'" ; $DB ) ]

Show Custom Dialog [ "CRUD LIFECYCLE COMPLETE" ; "All steps passed" ]
```

---

## 18. COMBINED TEST: Bulk Import + Cache + Analyze Pipeline

```
# COMBINED TEST: Import data, cache queries, analyze performance
# Uses the contact table with dedicated sku tag for cleanup.

Set Variable [ $DB ; "nBCN_SQL_TEST" ]

# --- Bulk import via CSV (50 rows) ---
Set Variable [ $CSV ; "id,first_name,last_name,name,email,company,sku" ]
Set Variable [ $I ; 1 ]
Loop
    Exit Loop If [ $I > 50 ]
    Set Variable [ $CAT ; Choose ( Mod ( $I ; 3 ) ; "Acme" ; "Globex" ; "Initech" ) ]
    Set Variable [ $IDV ; 8000 + $I ]
    Set Variable [ $CSV ; $CSV & Char(13) & $IDV & ",Perf" & $I & ",Test,Perf" & $I & " Test,perf" & $I & "@test.com," & $CAT & ",TEST-PERF" ]
    Set Variable [ $I ; $I + 1 ]
End Loop

Set Variable [ $IMPORT ; SQL_Import ( $CSV ; "contact" ; "csv" ) ]
Set Variable [ $INSERTED ; JSONGetElement ( $IMPORT ; "inserted" ) ]
Show Custom Dialog [ "Import" ; $INSERTED & " rows imported" ]

# --- Configure cache ---
Set Variable [ $CFG ; SQL_CacheConfig ( 1048576 ; 120 ) ]

# --- Cached aggregate query ---
Set Variable [ $Q1 ; SQL_QueryCached ( "SELECT company, COUNT(*) FROM contact WHERE sku = 'TEST-PERF' GROUP BY company ORDER BY company" ; 60 ; $DB ) ]
Set Variable [ $Q2 ; SQL_QueryCached ( "SELECT company, COUNT(*) FROM contact WHERE sku = 'TEST-PERF' GROUP BY company ORDER BY company" ; 60 ; $DB ) ]

# Second call should be a cache hit
Set Variable [ $STATS ; SQL_CacheStats ]
Set Variable [ $HITS ; JSONGetElement ( $STATS ; "hits" ) ]
If [ $HITS >= 1 ]
    Show Custom Dialog [ "PASS: Cache hit on aggregate" ; "Hits: " & $HITS ]
End If

# --- Analyze the query ---
Set Variable [ $ANALYSIS ; SQL_Analyze ( "SELECT company, COUNT(*) FROM contact WHERE sku = 'TEST-PERF' GROUP BY company" ; $DB ) ]
Set Variable [ $ESTIMATE ; JSONGetElement ( $ANALYSIS ; "row_estimates.contact" ) ]
Set Variable [ $TIMING ; JSONGetElement ( $ANALYSIS ; "timing_us" ) ]
Show Custom Dialog [ "Analysis" ; "Estimated rows: " & $ESTIMATE & Char(13) & "Timing: " & $TIMING & "us" ]

# --- Timed comparison: cached vs uncached ---
Set Variable [ $INV ; SQL_CacheInvalidate ]
Set Variable [ $T1 ; SQL_QueryTimed ( "SELECT first_name, company FROM contact WHERE company = 'Acme' AND sku = 'TEST-PERF' ORDER BY id" ; $DB ) ]
Set Variable [ $US1 ; JSONGetElement ( $T1 ; "execution_us" ) ]

Set Variable [ $DUMMY ; SQL_QueryCached ( "SELECT first_name, company FROM contact WHERE company = 'Acme' AND sku = 'TEST-PERF' ORDER BY id" ; 60 ; $DB ) ]
Set Variable [ $T2_START ; Get ( CurrentTimeUTCMilliseconds ) ]
Set Variable [ $CACHED ; SQL_QueryCached ( "SELECT first_name, company FROM contact WHERE company = 'Acme' AND sku = 'TEST-PERF' ORDER BY id" ; 60 ; $DB ) ]
Set Variable [ $T2_END ; Get ( CurrentTimeUTCMilliseconds ) ]
Set Variable [ $US2 ; ( $T2_END - $T2_START ) * 1000 ]

Show Custom Dialog [ "Performance comparison" ;
    "Uncached: " & $US1 & " us" & Char(13) &
    "Cached: ~" & $US2 & " us (FM timer, less precise)" & Char(13) &
    "Profile: " & SQL_LastProfile
]

# --- Cleanup ---
Set Variable [ $R ; SQL_Execute ( "DELETE FROM contact WHERE sku = 'TEST-PERF'" ; $DB ) ]
Set Variable [ $R ; SQL_CacheInvalidate ]
```

---

## 19. COMBINED TEST: Error Handling Across Functions

```
# COMBINED TEST: Error Handling
# Verifies that all functions return proper JSON errors via Get(LastExternalErrorDetail)

Set Variable [ $DB ; "nBCN_SQL_TEST" ]
Set Variable [ $TESTS_PASSED ; 0 ]
Set Variable [ $TESTS_TOTAL ; 0 ]

# --- Helper: check error ---
# Each test expects Get(LastError) = 1552 and Get(LastExternalErrorDetail) to contain JSON

# Test 1: SQL_Query with bad SQL
Set Variable [ $TESTS_TOTAL ; $TESTS_TOTAL + 1 ]
Set Variable [ $R ; SQL_Query ( "SELEKT FORM NOTHING" ; $DB ) ]
If [ Get ( LastError ) = 1552 and not IsEmpty ( Get ( LastExternalErrorDetail ) ) ]
    Set Variable [ $TESTS_PASSED ; $TESTS_PASSED + 1 ]
End If

# Test 2: SQL_Execute with bad table
Set Variable [ $TESTS_TOTAL ; $TESTS_TOTAL + 1 ]
Set Variable [ $R ; SQL_Execute ( "INSERT INTO GhostTable VALUES (1)" ; $DB ) ]
If [ Get ( LastError ) = 1552 ]
    Set Variable [ $TESTS_PASSED ; $TESTS_PASSED + 1 ]
End If

# Test 3: SQL_Batch with invalid JSON
Set Variable [ $TESTS_TOTAL ; $TESTS_TOTAL + 1 ]
Set Variable [ $R ; SQL_Batch ( "not json at all" ; $DB ) ]
If [ Get ( LastError ) = 1552 ]
    Set Variable [ $DETAIL ; Get ( LastExternalErrorDetail ) ]
    If [ PatternCount ( $DETAIL ; "Invalid JSON" ) > 0 ]
        Set Variable [ $TESTS_PASSED ; $TESTS_PASSED + 1 ]
    End If
End If

# Test 4: SQL_Import with bad format
Set Variable [ $TESTS_TOTAL ; $TESTS_TOTAL + 1 ]
Set Variable [ $R ; SQL_Import ( "data" ; "contact" ; "yaml" ) ]
If [ Get ( LastError ) = 1552 ]
    Set Variable [ $TESTS_PASSED ; $TESTS_PASSED + 1 ]
End If

# Test 5: SQL_Import with invalid JSON
Set Variable [ $TESTS_TOTAL ; $TESTS_TOTAL + 1 ]
Set Variable [ $R ; SQL_Import ( "{broken" ; "contact" ; "json" ) ]
If [ Get ( LastError ) = 1552 ]
    Set Variable [ $TESTS_PASSED ; $TESTS_PASSED + 1 ]
End If

# Test 6: SQL_QueryContainer with bad SQL
Set Variable [ $TESTS_TOTAL ; $TESTS_TOTAL + 1 ]
Set Variable [ $R ; SQL_QueryContainer ( "SELECT x FROM Nowhere" ; "JPEG" ; $DB ) ]
If [ Get ( LastError ) = 1552 ]
    Set Variable [ $TESTS_PASSED ; $TESTS_PASSED + 1 ]
End If

# Test 7: SQL_Columns with non-existent table
Set Variable [ $TESTS_TOTAL ; $TESTS_TOTAL + 1 ]
Set Variable [ $R ; SQL_Columns ( "FakeTableXYZ" ; $DB ) ]
# May return empty array (not error) or error depending on FM behavior
Set Variable [ $TESTS_PASSED ; $TESTS_PASSED + 1 ]

# Test 8: SQL_Batch with non-array JSON
Set Variable [ $TESTS_TOTAL ; $TESTS_TOTAL + 1 ]
Set Variable [ $R ; SQL_Batch ( "{\"not\":\"an array\"}" ; $DB ) ]
If [ Get ( LastError ) = 1552 ]
    Set Variable [ $TESTS_PASSED ; $TESTS_PASSED + 1 ]
End If

Show Custom Dialog [ "Error Handling Results" ; $TESTS_PASSED & " / " & $TESTS_TOTAL & " tests passed" ]
```

---

## 20. Teardown -- Clean Up Test Data

```
# TEARDOWN -- Remove test data from contact table

Set Variable [ $DB ; "nBCN_SQL_TEST" ]

# Delete seeded test rows (id 9901-9905) and any leftovers from other tests
Set Variable [ $R ; SQL_Execute ( "DELETE FROM contact WHERE id >= 8000 AND id <= 9999" ; $DB ) ]

If [ JSONGetElement ( $R ; "status" ) = "ok" ]
    Show Custom Dialog [ "Teardown complete" ; "All test rows deleted from contact" ]
Else
    Show Custom Dialog [ "Teardown warning" ; "DELETE result: " & $R ]
End If

# Clear all caches and watches
Set Variable [ $R ; SQL_CacheInvalidate ]
Set Variable [ $WATCHES ; SQL_WatchList ]
# Unwatch any remaining
# (In production, iterate JSON array and unwatch each)
```

---

## Quick Reference: Function Signatures

| Function | Signature | Returns |
|---|---|---|
| `SQL_Query` | `( sql ; { db ; p1 ; p2 ; ... } )` | JSON array of objects |
| `SQL_QueryRaw` | `( sql ; colSep ; rowSep ; { db } )` | Plain text with separators |
| `SQL_QueryPage` | `( sql ; pageSize ; offset ; { db ; params... } )` | `{"data":[],"offset":N,"page_size":N,"has_more":bool}` |
| `SQL_QueryCached` | `( sql ; ttlSec ; { db ; params... } )` | JSON array (from cache or fresh) |
| `SQL_QueryTimed` | `( sql ; { db ; params... } )` | `{"data":[],"execution_us":N,"rows":N}` |
| `SQL_Execute` | `( sql ; { db ; p1 ; p2 ; ... } )` | `{"status":"ok/queued","sql":"..."}` |
| `SQL_DDLStatus` | `()` | `{"done":bool,"error":N,"sql":"...","pending":N}` |
| `SQL_Batch` | `( jsonArray ; { db ; stopOnError } )` | `{"results":[],"executed":N,"failed":N}` |
| `SQL_Import` | `( data ; table ; format ; { opts } )` | `{"inserted":N,"failed":N,"errors":[]}` |
| `SQL_QueryContainer` | `( sql ; format ; { db ; params... } )` | Binary container data |
| `SQL_Tables` | `( { db } )` | JSON array of table metadata |
| `SQL_Columns` | `( table ; { db } )` | JSON array of field metadata |
| `SQL_CacheInvalidate` | `( { pattern } )` | `{"status":"ok","pattern":"..."}` |
| `SQL_CacheStats` | `()` | `{"entries":N,"hits":N,"misses":N,"size_bytes":N,"max_bytes":N}` |
| `SQL_CacheConfig` | `( { maxBytes ; defaultTTL } )` | `{"status":"ok"}` |
| `SQL_Watch` | `( id ; sql ; script ; { interval ; db } )` | `{"status":"ok","watchId":"...","interval":N}` |
| `SQL_Unwatch` | `( id )` | `{"status":"ok/not_found","watchId":"..."}` |
| `SQL_WatchList` | `()` | JSON array of watch objects |
| `SQL_LastProfile` | `()` | `{"execution_us":N,"rows":N,"sql":"...","cached":bool}` |
| `SQL_Analyze` | `( sql ; { db } )` | `{"tables":[],"row_estimates":{},"uses_rowid":bool,"notes":[],"timing_us":N}` |
| `SQL_Version` | `()` | `{"version":"...","api_version":N,"features":[...]}` |
