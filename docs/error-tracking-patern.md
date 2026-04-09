# FileMaker Plugin Error Tracking Pattern

How to handle `BE_GetLastError` / `BE_GetLastDDLError` and how to implement the same pattern in NBCN plugins.

---

## How BaseElements Does It

### Storage

Two `thread_local` global variables hold the last error state:

```cpp
thread_local fmx::errcode g_last_error;
thread_local fmx::errcode g_last_ddl_error;
```

`thread_local` ensures each FileMaker session (each user on Server, or the main thread on Pro) gets its own copy. No mutex needed, no cross-session contamination.

### Setting the Error

After every SQL execution in `BE_FileMakerSQL()`, the DDL error is captured from the command object:

```cpp
error = sql->execute( environment, text_result_wanted );
g_last_ddl_error = sql->get_ddl_error();
```

Inside `BESQLCommand::execute()`, the `ddl_error` member is only set when the SQL statement is a DDL command (CREATE TABLE, ALTER TABLE, DROP, etc.):

```cpp
if ( ddl ) {
    ddl_error = error;
}
```

For `g_last_error`, it is set in the `MapError()` utility which is called as the return value of most plugin functions:

```cpp
errcode MapError ( const errcode error, const bool map )
{
    // ...
    g_last_error = error;
    // ...
}
```

### Clearing the Error

A helper function `NoError()` is called at the **start** of every plugin function (except the error-getter itself):

```cpp
errcode NoError ( void )
{
    g_last_ddl_error = kNoError;
    g_last_error = kNoError;
    return g_last_error;
}
```

Typical function opening:

```cpp
fmx::errcode BE_SomeFunction( short funcId, const ExprEnv& environment,
                               const DataVect& parameters, Data& results )
{
    errcode error = NoError();   // <-- clears both g_last_error and g_last_ddl_error
    // ... function body ...
    return MapError( error );    // <-- sets g_last_error from this function's result
}
```

### Reading the Error (Without Clearing)

Both `BE_GetLastError` and `BE_GetLastDDLError` are registered to the **same C++ handler**, distinguished by `funcId`:

```cpp
g_be_plugin->RegisterFunction( kBE_GetLastError,    BE_GetLastError );
g_be_plugin->RegisterFunction( kBE_GetLastDDLError, BE_GetLastError );
```

The handler deliberately does **not** call `NoError()`:

```cpp
fmx::errcode BE_GetLastError( short funcId, const ExprEnv&,
                                const DataVect&, Data& results )
{
    errcode error = kNoError;    // NOT NoError() -- intentional

    if ( funcId == kBE_GetLastError ) {
        SetResult( g_last_error, results );
    } else if ( funcId == kBE_GetLastDDLError ) {
        SetResult( g_last_ddl_error, results );
    }

    return error;
}
```

### Lifecycle Summary

| Event | `g_last_error` | `g_last_ddl_error` |
|---|---|---|
| Any BE_ function called (start) | Cleared to 0 | Cleared to 0 |
| Any BE_ function returns | Set to function's error code | Unchanged (unless it was a SQL function) |
| `BE_FileMakerSQL` with DDL | Set to execution error | Set to DDL execution error |
| `BE_GetLastError` called | **Not cleared**, value returned | **Not cleared** |
| `BE_GetLastDDLError` called | **Not cleared** | **Not cleared**, value returned |

Key behaviors:

- The error **persists** across FileMaker script steps until the next BE_ function call
- Reading the error does **not** consume it -- you can call `BE_GetLastError` multiple times
- The error is **per-thread** -- safe for FileMaker Server multi-session use

### DDL Deferral (Advanced)

DDL commands cannot execute during a calculation context (FileMaker holds a schema lock). BaseElements defers them:

1. `BESQLCommand::execute()` detects a DDL statement and stashes the command in a global `g_ddl_command`
2. During `kFMXT_Idle`, the plugin executes the deferred command
3. **Caveat**: the deferred execution's error is captured in the command object's `ddl_error` member but is **not** propagated back to `g_last_ddl_error`. This means errors from deferred DDL are effectively lost in BaseElements' current implementation.

---

## Proposed Implementation for NBCN Plugins

### 1. Declare Thread-Local Error Globals

```cpp
// At file scope, after includes
thread_local fmx::errcode g_last_error     = 0;
thread_local fmx::errcode g_last_ddl_error = 0;
```

### 2. Clear-on-Entry Helper

```cpp
static fmx::errcode NoError()
{
    g_last_error     = kNoError;
    g_last_ddl_error = kNoError;
    return kNoError;
}
```

### 3. Map-on-Exit Helper

```cpp
static fmx::errcode MapError( fmx::errcode error )
{
    g_last_error = error;

    // Return 0 to FileMaker for plugin-internal errors
    // (FileMaker only understands its own error codes)
    if ( error > 0 && error < 100 ) {
        return error;   // standard FM error, pass through
    }
    return ( error != kNoError ) ? kErrorUnknown : kNoError;
}
```

Adjust the mapping logic based on which error codes you want FileMaker to handle natively vs. which should only be visible through `NBCN_GetLastError`.

### 4. Standard Function Pattern

Every plugin function except the error-getter follows this pattern:

```cpp
static FMX_PROC(fmx::errcode) Do_SomeFunction(
    short funcId, const fmx::ExprEnv& environment,
    const fmx::DataVect& parameters, fmx::Data& results )
{
    fmx::errcode error = NoError();   // clears both error globals

    try {
        // ... function body ...
    } catch ( ... ) {
        error = kErrorUnknown;
    }

    return MapError( error );         // persists error in g_last_error
}
```

### 5. SQL Execution with DDL Error Capture

If your plugin executes SQL (e.g., via `ExprEnv::ExecuteFileSQLTextResult`):

```cpp
static FMX_PROC(fmx::errcode) Do_ExecuteSQL(
    short funcId, const fmx::ExprEnv& environment,
    const fmx::DataVect& parameters, fmx::Data& results )
{
    fmx::errcode error = NoError();

    try {
        // ... parse parameters, build SQL ...

        fmx::TextUniquePtr resultText;
        error = environment.ExecuteFileSQLTextResult(
            *expression, *filename, *params, *resultText, '\t', '\n' );

        // If this was a DDL command, capture the error separately
        if ( is_ddl( sqlString ) ) {
            g_last_ddl_error = error;
        }

        if ( error == kNoError ) {
            // ... set results ...
        }

    } catch ( ... ) {
        error = kErrorUnknown;
    }

    return MapError( error );
}
```

### 6. Error-Getter Functions (No Clear)

Register two functions that share one handler:

```cpp
// In Do_PluginInit:
// NBCN_GetLastError    -> funcId 990
// NBCN_GetLastDDLError -> funcId 991

static FMX_PROC(fmx::errcode) Do_GetLastError(
    short funcId, const fmx::ExprEnv& environment,
    const fmx::DataVect& parameters, fmx::Data& results )
{
    // DO NOT call NoError() here -- intentional
    fmx::errcode error = kNoError;

    try {
        fmx::errcode value = ( funcId == 991 ) ? g_last_ddl_error : g_last_error;

        fmx::FixPtUniquePtr number;
        number->AssignDouble( static_cast<double>( value ) );
        results.SetAsNumber( *number );

    } catch ( ... ) {
        error = kErrorUnknown;
    }

    return error;   // NOT MapError -- do not overwrite g_last_error
}
```

### 7. Registration

```cpp
// In Do_PluginInit, after other registrations:

name->Assign( "NBCN_GetLastError", fmx::Text::kEncoding_UTF8 );
definition->Assign( "NBCN_GetLastError", fmx::Text::kEncoding_UTF8 );
description->Assign( "Error|Returns the error code from the last NBCN function call", fmx::Text::kEncoding_UTF8 );
fmx::ExprEnv::RegisterExternalFunctionEx(
    *pluginID, 990, *name, *definition, *description, 0, 0, flags, Do_GetLastError );

name->Assign( "NBCN_GetLastDDLError", fmx::Text::kEncoding_UTF8 );
definition->Assign( "NBCN_GetLastDDLError", fmx::Text::kEncoding_UTF8 );
description->Assign( "Error|Returns the error code from the last DDL operation", fmx::Text::kEncoding_UTF8 );
fmx::ExprEnv::RegisterExternalFunctionEx(
    *pluginID, 991, *name, *definition, *description, 0, 0, flags, Do_GetLastError );
```

### 8. DDL Detection Helper

```cpp
static bool is_ddl( const std::string& sql )
{
    // Trim leading whitespace and compare prefix (case-insensitive)
    auto pos = sql.find_first_not_of( " \t\n\r" );
    if ( pos == std::string::npos ) return false;

    std::string prefix = sql.substr( pos, 6 );
    std::transform( prefix.begin(), prefix.end(), prefix.begin(), ::toupper );

    return ( prefix.substr(0, 6) == "CREATE" ||
             prefix.substr(0, 5) == "ALTER"  ||
             prefix.substr(0, 4) == "DROP"   );
}
```

### 9. Unregistration

```cpp
// In Do_PluginShutdown:
fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, 990 );
fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, 991 );
```

---

## Usage in FileMaker Scripts

```
# Execute a DDL command
Set Variable [ $result ; NBCN_ExecuteSQL( "CREATE TABLE MyTable ( id INT PRIMARY KEY )" ) ]

# Check if it worked
Set Variable [ $ddlErr ; NBCN_GetLastDDLError ]
If [ $ddlErr ≠ 0 ]
    Show Custom Dialog [ "DDL failed with error: " & $ddlErr ]
End If

# The error persists until the next NBCN_ call
Set Variable [ $ddlErr2 ; NBCN_GetLastDDLError ]
# $ddlErr2 still equals $ddlErr

# But calling any other NBCN function clears it
Set Variable [ $x ; NBCN_SomeOtherFunction( ... ) ]
Set Variable [ $ddlErr3 ; NBCN_GetLastDDLError ]
# $ddlErr3 is now 0
```

---

## Design Decisions

1. **`thread_local` vs global with mutex**: `thread_local` is simpler and faster. Each FileMaker Server session runs on its own thread, so this gives per-session error isolation with zero locking overhead.

2. **Clear-on-entry vs clear-on-read**: BaseElements clears on entry to the next function, not on read. This allows calling `BE_GetLastError` multiple times (e.g., log it and then branch on it). This is the recommended approach.

3. **Shared handler for both error functions**: Using a single C++ function with `funcId` dispatch reduces code duplication. Both functions return a number and differ only in which global they read.

4. **`MapError` vs raw return**: FileMaker only understands its own error codes (1-899 roughly). Plugin-internal errors should be stored in `g_last_error` for retrieval via `NBCN_GetLastError`, but the function return to FileMaker should be mapped to a generic error or 0.

5. **Function IDs 990-991**: Reserved high IDs for utility functions, keeping them separate from feature function IDs (100+).
