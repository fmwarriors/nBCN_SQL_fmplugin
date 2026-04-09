# nBCN_SQL Plugin Documentation

A modern FileMaker plugin built on the Claris FileMaker Plugin SDK (v22) that extends SQL capabilities beyond native `ExecuteSQL()` with JSON output, parameterized queries, DDL/DML support, container handling, caching, and reactive queries.

---

## Overview

nBCN_SQL closes the gaps left by FileMaker's native SQL functions and existing third-party solutions by providing:

- **Complete SQL Support**: SELECT, DDL, DML, and TRUNCATE operations
- **JSON-First Output**: Structured data instead of delimiter-separated text
- **Parameterized Queries**: SQL injection protection with variadic bind parameters
- **Container Field Support**: INSERT/UPDATE containers via SQL bind parameters
- **Advanced Features**: Query caching, profiling, reactive queries, and schema introspection
- **Server-Safe Design**: Per-session state management for FileMaker Server compatibility

---

## Installation

1. Download the appropriate plugin file for your platform:
   - macOS: `nBCN_SQL.fmplugin`
   - Windows: `nBCN_SQL.fmx` (32-bit) or `nBCN_SQL.fmx64` (64-bit)
   - Linux: `nBCN_SQL.fmx`

2. Install in FileMaker's Extensions folder:
   - macOS: `/Library/FileMaker/Extensions/` or `~/Library/Application Support/FileMaker/Extensions/`
   - Windows: `C:\Program Files\FileMaker\FileMaker Pro\Extensions\`
   - Linux: `/opt/filemaker/extensions/`

3. Restart FileMaker
4. Verify installation with `SQL_Version()`

---

## Quick Start

```filemaker
// Basic query with compact JSON output
Set Variable [ $result ; SQL_Query( "SELECT * FROM customers WHERE city = ?" ; "" ; "Madrid" ) ]
// Returns: {"columns": ["id", "name", "city"], "data": [[1, "Alice", "Madrid"], [2, "Bob", "Madrid"]]}

// Execute DDL to create a table
Set Variable [ $status ; SQL_Execute( "CREATE TABLE log (id INTEGER, message TEXT, created TIMESTAMP)" ) ]

// Import CSV data
Set Variable [ $import ; SQL_Import( $csvData ; "products" ; "csv" ; "{\"headers\":true}" ) ]
```

---

## Function Categories

### Query Functions
- [SQL_Query](100.md) - SELECT with JSON array output, parameterized
- [SQL_QueryPage](101.md) - Paginated SELECT with OFFSET/FETCH
- [SQL_QueryRaw](102.md) - Legacy separator-delimited output
- [SQL_QueryCached](103.md) - SELECT with in-memory LRU cache
- [SQL_QueryTimed](104.md) - SELECT with microsecond execution timing

### Write Functions
- [SQL_Execute](105.md) - DDL/DML operations (CREATE, ALTER, DROP, INSERT, UPDATE, DELETE)
- [SQL_Batch](106.md) - Execute multiple SQL statements from JSON array
- [SQL_Import](107.md) - Bulk import from CSV/JSON/NDJSON formats

### Status Functions
- [SQL_DDLStatus](108.md) - Status of last deferred DDL command

### Container Functions
- [SQL_QueryContainer](109.md) - Return container data in specific formats

### Schema Functions
- [SQL_Tables](110.md) - List tables with metadata
- [SQL_Columns](111.md) - List table fields with metadata

### Cache Management
- [SQL_CacheInvalidate](112.md) - Invalidate cache entries
- [SQL_CacheStats](113.md) - Cache performance statistics
- [SQL_CacheConfig](114.md) - Configure cache limits and TTL

### Reactive Queries
- [SQL_Watch](115.md) - Register polling query with script trigger
- [SQL_Unwatch](116.md) - Remove a registered watch
- [SQL_WatchList](117.md) - List active watches

### Profiling & Analysis
- [SQL_LastProfile](118.md) - Last query execution details
- [SQL_Analyze](119.md) - Query analysis with optimization hints

### Utility Functions
- [SQL_Version](120.md) - Plugin version and feature information

---

## Key Features

### Parameterized Queries
All SQL functions support parameterized queries to prevent SQL injection:

```filemaker
SQL_Query( "SELECT * FROM users WHERE email = ? AND status = ?" ; "" ; $email ; "active" )
```

### Container Field Support
Insert and retrieve container fields through SQL:

```filemaker
// Insert container
SQL_Execute( "INSERT INTO documents (name, file) VALUES (?, ?)" ; "" ; "Report.pdf" ; $container )

// Retrieve container as JPEG
SQL_QueryContainer( "SELECT file FROM documents WHERE id = ?" ; "JPEG" ; "" ; $docId )
```

### Query Caching
Cache frequently used queries for better performance:

```filemaker
// Cache for 5 minutes (300 seconds)
SQL_QueryCached( "SELECT * FROM products WHERE category = ?" ; 300 ; "" ; $category )
```

### Reactive Queries
Automatically trigger scripts when data changes:

```filemaker
// Watch for new orders and refresh dashboard every 10 seconds
SQL_Watch( "new_orders" ; "SELECT COUNT(*) FROM orders WHERE status = 'new'" ; "RefreshDashboard" ; 10 )
```

---

## Error Handling

Use FileMaker's built-in error functions to handle plugin errors:

```filemaker
Set Variable [ $result ; SQL_Query( "SELECT * FROM nonexistent_table" ) ]
If [ Get(LastError) = 1552 ]
  Set Variable [ $errorDetail ; Get(LastExternalErrorDetail) ]
  // $errorDetail contains JSON with error details
End If
```

---

## Compatibility

| Feature | Minimum FileMaker Version |
|---|---|
| Core SQL functions | FileMaker 13 (API 54) |
| BinaryData streaming | FileMaker 14 (API 55) |
| Session/File ID support | FileMaker 15 (API 56) |
| Script steps & error detail | FileMaker 16 (API 57) |
| EvaluateGetFunction | FileMaker 18 (API 60) |
| Microsecond timing | FileMaker 19.6 (API 68) |
| Schema change callback | FileMaker 21.1 (API 75) |

Use `SQL_Version()` to check which features are available on your system.

---

## Limitations

- **No Transactions**: Each SQL statement auto-commits (no transaction control APIs available)
- **Single Database Target**: Each SQL statement targets one FileMaker file
- **SQL-92 Entry Level**: No window functions, CTEs, or advanced SQL features
- **Reactive Query Timing**: Desktop idle fires every 30-60 seconds; Server is more responsive

---

## Getting Help

- Check individual function documentation for detailed syntax and examples
- Use `SQL_Version()` to verify plugin installation and available features
- Enable error handling with `Get(LastExternalErrorDetail)` for debugging
- Refer to the main project README.md for architectural details

---

*For detailed implementation information and design decisions, see the project's SQL.md design document.*
