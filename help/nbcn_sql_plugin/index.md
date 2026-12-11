# nBCN_SQL Plugin Documentation

A modern FileMaker plugin built on the Claris FileMaker Plugin SDK (v22) that extends SQL capabilities beyond native `ExecuteSQL()` with JSON output, parameterized queries, DDL/DML support, container handling, caching, and reactive queries.

---

## Overview

nBCN_SQL closes the gaps left by FileMaker's native SQL functions and existing third-party solutions by providing:

- **Complete SQL Support**: SELECT, DDL, DML, and TRUNCATE operations
- **JSON-First Output**: Structured data instead of delimiter-separated text
- **Parameterized Queries**: SQL injection protection with variadic bind parameters
- **Container Field Support**: INSERT/UPDATE containers via SQL bind parameters
- **Advanced Features**: Profiling and schema introspection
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

> **Note:** The 1.0.11 macOS download is an unsigned-for-distribution development build. It is signed with an Apple Development certificate and is not notarized, so macOS Gatekeeper may block it and FileMaker Pro may not load it on other Macs. Use a Developer ID–signed and notarized build for general distribution.

---

## Quick Start

```filemaker
// Basic query with compact JSON output
Set Variable [ $result ; SQL_Query( "SELECT * FROM customers WHERE city = ?" ; "" ; "Madrid" ) ]
// Returns: {"columns": ["id", "name", "city"], "data": [[1, "Alice", "Madrid"], [2, "Bob", "Madrid"]]}

// Execute DDL to create a table
Set Variable [ $status ; SQL_Execute( "CREATE TABLE log (id INTEGER, message TEXT, created TIMESTAMP)" ) ]

```

---

## Function Categories

### Query Functions
- [SQL_Query](100.md) - SELECT with JSON array output, parameterized
- [SQL_QueryRaw](101.md) - Legacy separator-delimited output

### Write Functions
- [SQL_Execute](102.md) - DDL/DML operations (CREATE, ALTER, DROP, INSERT, UPDATE, DELETE)
- [SQL_Batch](103.md) - Execute multiple SQL statements from JSON array

### Status Functions
- [SQL_DDLStatus](104.md) - Status of last deferred DDL command

### Container Functions
- [SQL_QueryContainer](105.md) - Return container data in specific formats

### Schema Functions
- [SQL_Tables](106.md) - List tables with metadata
- [SQL_Columns](107.md) - List table fields with metadata

### Profiling & Analysis
- [SQL_LastProfile](108.md) - Last query execution details
- [SQL_Analyze](109.md) - Query analysis with optimization hints

### Utility Functions
- [SQL_Version](110.md) - Plugin version and feature information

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

---

## Getting Help

- Check individual function documentation for detailed syntax and examples
- Use `SQL_Version()` to verify plugin installation and available features
- Enable error handling with `Get(LastExternalErrorDetail)` for debugging
- Refer to the main project README.md for architectural details

---

*For detailed implementation information and design decisions, see the project's SQL.md design document.*
