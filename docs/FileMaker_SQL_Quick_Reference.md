# FileMaker SQL Quick Reference

## Overview
- FileMaker ODBC/JDBC drivers support SQL-92 entry-level conformance with some intermediate features
- ExecuteSQL function supports SELECT statements only
- Unicode support via Unicode API (use ASCII for field/table names)
- Field/table names starting with non-alphabetic chars must be quoted: `"_LASTNAME"`

## SQL Statements

### SELECT
```sql
SELECT [DISTINCT] {* | column_expression [[AS] alias],...}
FROM table_name [alias], ...
[ WHERE expr1 rel_operator expr2 ]
[ GROUP BY {column_expression, ...} ]
[ HAVING expr1 rel_operator expr2 ]
[ UNION [ALL] (SELECT...) ]
[ ORDER BY {sort_expression [DESC | ASC]}, ... ]
[ OFFSET n {ROWS | ROW} ]
[ FETCH FIRST [ n [ PERCENT ] ] { ROWS | ROW } {ONLY | WITH TIES } ]
[ FOR UPDATE [OF {column_expression, ...}] ]
```

**Key clauses:**
- **DISTINCT**: Eliminates duplicate rows
- **FROM**: Required; supports INNER JOIN, LEFT OUTER JOIN (RIGHT OUTER JOIN and FULL OUTER JOIN not supported)
- **WHERE**: Filter conditions (NOT expr also valid)
- **GROUP BY**: Group by column(s), returns one row per group
- **HAVING**: Conditions on grouped results
- **UNION/UNION ALL**: Combine SELECT results; column counts/types must match
- **ORDER BY**: Sort by field name or position (1, 2, etc.); default ASC
- **OFFSET n ROWS**: Skip n rows before returning results
- **FETCH FIRST [n] ROWS [ONLY|WITH TIES]**: Limit returned rows; WITH TIES requires ORDER BY
- **FOR UPDATE**: Lock records for positioned updates/deletes; column_expressions optional and ignored

### DELETE
```sql
DELETE FROM table_name [ WHERE { conditions } ]
```
- Without WHERE: deletes all records (table remains)

### INSERT
```sql
INSERT INTO table_name [(column_name, ...)] VALUES (expr, ...) 
INSERT INTO table_name [(column_name, ...)] SELECT ...
```
- Column names optional if providing values for all columns in defined order
- Character values enclosed in single quotes; escape quote with two quotes: `'Don''t'`
- Container fields: INSERT text only unless using parameterized statements and streaming
  - Filename syntax: `? AS 'filename.ext'` (type deduced from extension)
  - PutAs function: `PutAs(col, 'type')`
- SELECT statement evaluated before insertion; column counts must match

### UPDATE
```sql
UPDATE table_name SET column_name = expr, ... [ WHERE { conditions } ]
```
- Multiple columns in one statement
- Character values enclosed in single quotes; escape with two quotes
- Subqueries allowed (enclosed in parentheses)
- Container fields: UPDATE text only unless using parameterized statements
  - Filename syntax: `? AS 'filename.ext'`
  - PutAs function: `PutAs(col, 'type')`

### CREATE TABLE
```sql
CREATE TABLE table_name ( 
  field_name field_type [[repetitions]] 
  [DEFAULT expr] [UNIQUE | NOT NULL | PRIMARY KEY | GLOBAL] 
  [EXTERNAL relative_path_string [SECURE | OPEN calc_path_string]]
  ...
)
```
- Table name: 100 char limit, must start with alphabetic char
- Field repetitions: 1-32000 in brackets after type
- **Data types**: NUMERIC, DECIMAL, INT, DATE, TIME, TIMESTAMP, VARCHAR, CHARACTER VARYING, BLOB, VARBINARY, LONGVARBINARY, BINARY VARYING
  - NUMERIC/DECIMAL: specify precision/scale: `DECIMAL(10,0)`
  - TIME/TIMESTAMP: specify precision: `TIMESTAMP(6)`
  - VARCHAR/CHARACTER VARYING: specify length: `VARCHAR(255)`
- **DEFAULT**: Constant value or expression (USER, USERNAME, CURRENT_USER, CURRENT_DATE, CURDATE, CURRENT_TIME, CURTIME, CURRENT_TIMESTAMP, CURTIMESTAMP, NULL)
- **UNIQUE**: Sets unique validation
- **NOT NULL**: Sets not empty validation; field flagged required
- **Container fields**: Use BLOB, VARBINARY, or BINARY VARYING
- **External storage**: EXTERNAL 'path/' SECURE or OPEN 'subfolder' (use forward slashes)

### ALTER TABLE
```sql
ALTER TABLE table_name ADD [COLUMN] column_definition
ALTER TABLE table_name DROP [COLUMN] unqualified_column_name
ALTER TABLE table_name ALTER [COLUMN] column_definition SET DEFAULT expr 
ALTER TABLE table_name ALTER [COLUMN] column_definition DROP DEFAULT 
```
- One column per statement
- SET/DROP DEFAULT affects only new rows, not existing data

### TRUNCATE TABLE
```sql
TRUNCATE TABLE table_name
```
- Deletes all records (table remains); no WHERE clause allowed
- Does not affect related tables
- Requires lock on all records; error 301 if any record locked

### CREATE INDEX
```sql
CREATE INDEX ON table_name.column_name
CREATE INDEX ON table_name (column_name)
```
- Single column only (multi-column not supported)
- Not allowed on: container fields, summary fields, global storage fields, unstored calculated fields
- Text columns: sets Minimal indexing storage
- Non-text columns: sets All indexing storage
- Any column: sets Automatically create indexes as needed

### DROP INDEX
```sql
DROP INDEX ON table_name.column_name
DROP INDEX ON table_name (column_name)
```
- Sets indexing storage to None; clears auto-create option
- PREVENT INDEX CREATION attribute not supported

## Constants & Formats

**Text**: `'text'` (single quotes; escape with `''`)

**Numbers**: `1.05`, `999`

**Date formats**:
- SQL-92: `DATE 'YYYY-MM-DD'`
- ODBC/JDBC: `{D 'YYYY-MM-DD'}`, `{MM/DD/YYYY}`, `{MM/DD/YY}` (2-digit year not recommended)

**Time formats**:
- SQL-92: `TIME 'HH:MM:SS'`
- ODBC/JDBC: `{T 'HH:MM:SS'}`, `{HH:MM:SS}`

**Timestamp formats**:
- SQL-92: `TIMESTAMP 'YYYY-MM-DD HH:MM:SS'`
- ODBC/JDBC: `{TS 'YYYY-MM-DD HH:MM:SS'}`, `{MM/DD/YYYY HH:MM:SS}`, `{MM/DD/YY HH:MM:SS}`

**Scientific notation**: `3.4E+7`, `3.4E-6`

## Operators

**Numeric**: `+`, `-`, `*`, `/`, `^` or `**` (exponentiation); unary `+` or `-`

**Character concatenation**:
- `+` (keep trailing blanks): `first_name + last_name`
- `-` (move trailing blanks to end): `first_name - last_name`

**Date**:
- `+` (add days): `hire_date + 5`
- `-` (subtract days): `hire_date - 10` or find days between dates: `hire_date - DATE '2019-01-01'`

**Relational**:
- `=`, `<>`, `>`, `>=`, `<`, `<=`
- `LIKE`, `NOT LIKE` (pattern matching)
- `IS NULL`, `IS NOT NULL`
- `BETWEEN` (range)
- `IN` (set membership), `NOT IN`
- `EXISTS` (subquery returns ≥1 record)
- `ANY` (compare to each subquery value; must follow relational op)
- `ALL` (compare to all subquery values; must follow relational op)

**Logical**:
- `AND`, `OR`, `NOT`

**Operator precedence** (highest to lowest):
1. Unary `-`, `+`
2. `^`, `**`
3. `*`, `/`
4. `+`, `-`
5. `=`, `<>`, `<`, `<=`, `>`, `>=`, LIKE, NOT LIKE, IS NULL, IS NOT NULL, BETWEEN, IN, EXISTS, ANY, ALL
6. NOT
7. AND
8. OR

## Functions

### Aggregate (return single value from records)
- **SUM(expr)**: Total
- **AVG(expr)**: Average
- **COUNT(expr)**: Count non-null values; `COUNT(*)` includes null
- **COUNT(DISTINCT expr)**: Count unique values
- **MAX(expr)**: Maximum value
- **MIN(expr)**: Minimum value

*Note: Cannot nest aggregate functions as arguments; but can use non-aggregate functions as arguments to aggregate*

### String Functions
- **CHR(code)**: ASCII code to char
- **CURRENT_USER**, **USERNAME**, **USER**: Login ID
- **DAYNAME(date)**: Day name
- **LEFT(string, n)**: First n chars
- **RIGHT(string, n)**: Last n chars
- **LOWER(string)**: Lowercase
- **LTRIM(string)**: Remove leading blanks
- **MONTHNAME(date)**: Month name
- **RTRIM(string)**: Remove trailing blanks
- **SPACE(n)**: String of n blanks
- **STRVAL(value)**: Convert any type to string
- **SUBSTR(string, start [, length])**: Substring
- **SUBSTRING(string, start [, length])**: Substring (same as SUBSTR)
- **TRIM(string)**: Remove leading/trailing blanks
- **UPPER(string)**: Uppercase

*Deprecated: **TIME()**, **TIMEVAL()***

### Numeric Functions
- **ABS(n)**: Absolute value
- **ATAN(n)**, **ATAN2(x, y)**: Arc tangent (radians)
- **CEIL/CEILING(n)**: Smallest integer ≥ n
- **DAY(date)**: Day part
- **DEG/DEGREES(radians)**: Convert to degrees
- **DAYOFWEEK(date)**: 1-7
- **EXP(n)**: e raised to power
- **FLOOR(n)**: Largest integer ≤ n
- **HOUR(time)**: Hour part
- **INT(n)**: Integer part
- **LENGTH(string)**: String length
- **LN(n)**: Natural logarithm
- **LOG(n)**: Common logarithm
- **MAX(n1, n2)**: Larger of two
- **MIN(n1, n2)**: Smaller of two
- **MINUTE(time)**: Minute part
- **MOD(n1, n2)**: Remainder of division
- **MONTH(date)**: Month part
- **NUMVAL(string)**: String to number (fails if invalid)
- **PI()**: π constant
- **RADIANS(degrees)**: Convert to radians
- **ROUND(n, scale)**: Round; negative scale rounds left of decimal
- **SECOND(time)**: Seconds part
- **SIGN(n)**: -1 (negative), 0 (zero), 1 (positive)
- **SIN(n)**, **COS(n)**, **TAN(n)**: Trigonometric
- **SQRT(n)**: Square root
- **YEAR(date)**: Year part

### Date Functions
- **CURDATE/CURRENT_DATE()**: Today
- **CURTIME/CURRENT_TIME()**: Current time
- **CURTIMESTAMP/CURRENT_TIMESTAMP()**: Current timestamp
- **DATE()/TODAY()**: Today (deprecated; use CURRENT_DATE)
- **DATEVAL(string)**: String to date
- **TIMESTAMPVAL(string)**: String to timestamp

*Deprecated: **DATE()***

### Conditional Functions
- **CASE WHEN**: Simple or searched format for conditional returns
- **COALESCE(value1, value2, ...)**: Return first non-NULL value
- **NULLIF(value1, value2)**: Return NULL if equal; otherwise return value1

## Container Fields (BLOB)

**Retrieving file reference info:**
```sql
SELECT CAST(Company_Brochures AS VARCHAR) FROM Sales_Data
```

**Retrieving binary/JPEG data:**
```sql
SELECT GetAs(Company_Brochures, DEFAULT) FROM Sales_Data
SELECT GetAs(Company_Logo, 'JPEG') FROM Sales_Data
```

**GetAs() file types**: `'FILE'`, `'GIF'`, `'JPEG'`, `'TIFF'`, `'PDF'`, `'PNG'`

**Supported file types for INSERT/UPDATE**: GIF, JPEG, TIFF, PDF, PNG (unsupported types inserted as FILE)

## System Tables

**FileMaker_Tables**: Database table information
- TableName, TableId, BaseTableName, BaseFileName, ModCount

**FileMaker_Fields**: Field information for all table occurrences
- TableName, FieldName, FieldType, FieldId, FieldClass (Summary/Calculated/Normal), FieldReps, ModCount

**FileMaker_BaseTableFields**: Field information for source tables only (FileMaker 19.4.1+)
- BaseTableName, FieldName, FieldType, FieldId, FieldClass, FieldReps, ModCount

## System Columns

**ROWID**: Unique record ID (same as FileMaker Get(RecordID))

**ROWMODID**: Modification count (same as FileMaker Get(RecordModificationCount))

## Notes

- Empty strings stored as NULL; queries for empty strings return no records
- ExecuteSQL accepts only SQL-92 ISO date/time formats (no braces)
- Date/time format must match database locale
- FileMaker Server uses Unicode binary sort (different from language sorting)
- ODBC driver: ODBC 3.0 Level 1
- JDBC driver: Partial JDBC 3.0 support
- Portals not supported via ODBC/JDBC
