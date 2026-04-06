# FileMaker Plugin Development Reference

Comprehensive knowledge base for building FileMaker plugins using the Claris FileMaker Plugin SDK (v22, `kCurrentExtnVersion` = 76).

---

## 1. SDK Structure

```
PlugInSDK/
├── Headers/FMWrapper/
│   ├── FMXExtern.h        Entry point, macros, callback struct, message enums
│   ├── FMXCalcEngine.h    DataVect, RowVect, ExprEnv, registration methods
│   ├── FMXData.h          Data class (variant container)
│   ├── FMXText.h          Text class (Unicode strings)
│   ├── FMXFixPt.h         FixPt class (fixed-point numbers)
│   ├── FMXDateTime.h      DateTime class
│   ├── FMXBinaryData.h    BinaryData class (container fields)
│   ├── FMXTextStyle.h     CharacterStyle, Color classes
│   ├── FMXTypes.h         QuadChar, Locale classes
│   └── FMXClient.h        Exception handling (_fmxcpt)
├── Libraries/
│   ├── Mac/               FMWrapper.framework (universal arm64+x86_64)
│   ├── Win/Win32/          FMWrapper.lib (32-bit)
│   ├── Win/x64/            FMWrapper.lib (64-bit)
│   └── Linux/U22|U24/      libFMWrapper (x64, arm64)
├── MiniExample/            Sample plugin project
└── README.txt              SDK changelog and overview
```

---

## 2. Plugin Architecture

### Entry Point

Every plugin exports one function and declares one global pointer:

```cpp
#include "FMWrapper/FMXExtern.h"
#include "FMWrapper/FMXTypes.h"
#include "FMWrapper/FMXText.h"
#include "FMWrapper/FMXData.h"
#include "FMWrapper/FMXCalcEngine.h"

FMX_ExternCallPtr gFMX_ExternCallPtr( nullptr );

void FMX_ENTRYPT FMExternCallProc( FMX_ExternCallPtr pb )
{
    gFMX_ExternCallPtr = pb;

    switch ( pb->whichCall )
    {
        case kFMXT_Init:              pb->result = Do_PluginInit( pb->extnVersion ); break;
        case kFMXT_Idle:              Do_PluginIdle( pb->parm1, pb->parm2 ); break;
        case kFMXT_Shutdown:          Do_PluginShutdown( pb->extnVersion ); break;
        case kFMXT_DoAppPreferences:  Do_PluginPrefs(); break;
        case kFMXT_GetString:
            Do_GetString(
                static_cast<fmx::uint32>( pb->parm1 ),
                static_cast<fmx::uint32>( pb->parm2 ),
                static_cast<fmx::uint32>( pb->parm3 ),
                reinterpret_cast<fmx::unichar16*>( pb->result ) );
            break;
        case kFMXT_SessionShutdown:   Do_SessionShutdown( pb->parm2 ); break;
        case kFMXT_FileShutdown:      Do_FileShutdown( pb->parm2, pb->parm3 ); break;
    }
}
```

### Message Dispatch

| Constant | Value | Purpose | Enabled by OptionsStr |
| -------- | ----- | ------- | --------------------- |
| `kFMXT_Init` | 0 | Register functions/steps | char 8 = 'Y' |
| `kFMXT_Idle` | 1 | Periodic idle callback | char 9 = 'Y' |
| `kFMXT_Shutdown` | 4 | Unregister and cleanup | char 8 = 'Y' |
| `kFMXT_DoAppPreferences` | 5 | Configure button clicked | char 6 = 'Y' |
| `kFMXT_GetString` | 7 | Plugin metadata requests | Always |
| `kFMXT_SessionShutdown` | 8 | User session ended | char 10 = 'Y' |
| `kFMXT_FileShutdown` | 9 | File closed | char 10 = 'Y' |
| `kFMXT_SchemaChange` | 10 | Schema change (server, v21.1+) | char 10 = 'Y' |

### Options String (11 characters)

```
Position:  1234 5 6 7 8 9 10 11
Example:  "MYPl 1 Y n Y Y Y  n"
           ──── ─ ─ ─ ─ ─ ─  ─
            │   │ │ │ │ │ │  └─ Always "n"
            │   │ │ │ │ │ └──── "Y" = Session/File/Schema notifications
            │   │ │ │ │ └────── "Y" = Idle messages
            │   │ │ │ └──────── "Y" = Init/Shutdown messages
            │   │ │ └────────── Always "n"
            │   │ └──────────── "Y" = Configure button, "n" = no config
            │   └────────────── Always "1"
            └──────────────────  4-char Plugin ID (must match QuadChar)
```

### GetString Handler

```cpp
static void Do_GetString( fmx::uint32 whichString, fmx::uint32, fmx::uint32, fmx::unichar16* outBuffer )
{
    switch ( whichString )
    {
        case kFMXT_NameStr:      CopyToBuffer( "My Plugin", outBuffer ); break;      // 128
        case kFMXT_AppConfigStr: CopyToBuffer( "Configure", outBuffer ); break;      // 129
        case kFMXT_OptionsStr:   CopyToBuffer( "MYPl1nYYnnn", outBuffer ); break;    // 131
        case kFMXT_HelpURLStr:   CopyToBuffer( "https://example.com", outBuffer ); break; // 132
    }
}

static void CopyToBuffer( const char* src, fmx::unichar16* dest )
{
    while ( *src ) { *dest++ = static_cast<fmx::unichar16>( *src++ ); }
    *dest = 0;
}
```

---

## 3. Interaction Mechanisms

### 3.1 External Functions

Callable from calculations and scripts, synchronous, return a single value.

**Registration (in Init):**

```cpp
fmx::ExprEnv::RegisterExternalFunctionEx(
    pluginId,            // QuadChar - must match OptionsStr chars 1-4
    functionId,          // short - unique ID (100, 101, 102...)
    functionName,        // Text - "PLID_FunctionName"
    functionPrototype,   // Text - "PLID_FunctionName( param1 ; param2 )"
    functionDescription, // Text - "type ahead words|Description text"
    minArgs,             // short - minimum parameters (0+)
    maxArgs,             // short - maximum parameters (-1 = variadic)
    compatibleOnFlags,   // uint32 - platform flags
    funcPtr              // ExtPluginType - callback pointer
);
```

**Callback signature:**

```cpp
static FMX_PROC(fmx::errcode) MyFunction(
    short funcId,
    const fmx::ExprEnv& environment,
    const fmx::DataVect& dataVect,
    fmx::Data& results )
{
    if ( dataVect.Size() < 1 ) return 960;

    const fmx::Text& param1 = dataVect.AtAsText( 0 );
    // ... do work ...

    fmx::TextUniquePtr output;
    output->Assign( "result", fmx::Text::kEncoding_UTF8 );
    results.SetAsText( *output, results.GetLocale() );
    return 0;
}
```

**Unregistration (in Shutdown):**

```cpp
fmx::ExprEnv::UnRegisterExternalFunction( pluginId, functionId );
```

**Variadic functions:** Set `maxArgs = -1`, then iterate `dataVect.Size()`.

### 3.2 Script Steps

Appear in Script Workspace (v16+), can write to fields/variables via Target parameter, have XML-defined UI.

**Registration:**

```cpp
fmx::ExprEnv::RegisterScriptStep(
    pluginId, scriptStepId, scriptStepName,
    scriptStepDefinition,    // XML string defining UI
    scriptStepDescription, compatibleOnFlags, funcPtr );
```

**XML UI definition:**

```xml
<PluginStep>
    <Parameter Type="target" Label="Result" ShowInLine="true"/>
    <Parameter Type="calc" DataType="text" ShowInline="true" Label="Input" ID="0"/>
    <Parameter Type="bool" ShowInline="false" Label="Verbose" ID="1"/>
    <Parameter Type="list" ShowInline="true" Label="Format" Default="1" ID="2">
        <Value ID="1">JSON</Value>
        <Value ID="2">XML</Value>
        <Value ID="3">CSV</Value>
    </Parameter>
</PluginStep>
```

**Parameter types:**
- `target` -- Field/variable picker; result written here (not in DataVect)
- `calc` -- Calculation expression; evaluated result in DataVect at ID position
- `bool` -- Checkbox; boolean in DataVect at ID position
- `list` -- Dropdown; selected Value ID (number) in DataVect at ID position

### 3.3 ExprEnv Callbacks

From inside a handler, you can call back into FileMaker:

```cpp
env.Evaluate( expression, result );                           // evaluate any FM calculation
env.EvaluateGetFunction( kGet_AccountName, result );          // call Get() functions (v18+)
env.ExecuteFileSQL( sql, filename, params, rowVectResult );   // execute SQL (structured)
env.ExecuteFileSQLTextResult( sql, filename, params, result, colSep, rowSep ); // SQL (text)
```

**Start a script (global, anywhere):**

```cpp
FMX_StartScript( &fileNameText, &scriptNameText, kFMXT_Pause, &parameterData );
```

**Get environment outside handler (e.g., idle):**

```cpp
fmx::ExprEnvUniquePtr env;
FMX_SetToCurrentEnv( &(*env) );
// Returns error 100 if no file open, but env still usable for non-file ops
```

### 3.4 Lifecycle Notifications

| Event | Callback | Available since |
| ----- | -------- | --------------- |
| Idle | `kFMXT_Idle` (levels: UserIdle, UserNotIdle, ScriptPaused, ScriptRunning, Unsafe) | Always |
| Session shutdown | `kFMXT_SessionShutdown` (sessionID) | v15 |
| File shutdown | `kFMXT_FileShutdown` (sessionID, fileID) | v15 |
| Schema change | `kFMXT_SchemaChange` (JSON with account, catalog, file, id, user) | v21.1 (server only) |

### 3.5 Limitations

- No push/async callbacks out to FileMaker
- No direct field read/write -- must go through ExprEnv or return values
- Cannot inject FileMaker UI elements

---

## 4. FMX Type Reference

### Memory Management

All FMX objects use `UniquePtr` wrappers -- never raw `new`:

```
TextUniquePtr, FixPtUniquePtr, DateTimeUniquePtr, DataUniquePtr,
DataVectUniquePtr, RowVectUniquePtr, BinaryDataUniquePtr,
ExprEnvUniquePtr, QuadCharUniquePtr, LocaleUniquePtr,
CharacterStyleUniquePtr, ColorUniquePtr
```

Construction is zero-argument (creates empty, usable object).

### Text

```cpp
fmx::TextUniquePtr text;
text->Assign( "hello", fmx::Text::kEncoding_UTF8 );
text->SetText( otherText, startPos, size );
text->AppendText( otherText, startPos, size );
text->InsertText( otherText, insertPos );
text->DeleteText( startPos, size );

uint32 size = text->GetSize();                                // character count
text->GetBytes( buffer, bufferSize, 0, size, fmx::Text::kEncoding_UTF8 );
uint32 pos = text->Find( target, 0 );                        // kSize_Invalid if not found
uint32 pos = text->FindIgnoringCase( target, 0 );
text->Uppercase( locale );
text->Lowercase( locale );
```

### Data (variant container)

```cpp
// DataType enum: kDTInvalid, kDTText, kDTNumber, kDTDate, kDTTime, kDTTimeStamp, kDTBinary, kDTBoolean

// Getters
const Text&       data.GetAsText();
const FixPt&      data.GetAsNumber();
const DateTime&   data.GetAsDate();
const DateTime&   data.GetAsTime();
const DateTime&   data.GetAsTimeStamp();
bool              data.GetAsBoolean();
const BinaryData& data.GetBinaryData();
DataType          data.GetNativeType();
bool              data.IsEmpty();

// Setters
data.SetAsText( text, locale );
data.SetAsNumber( fixPt );
data.SetAsDate( dateTime, locale );
data.SetAsTime( dateTime, locale );
data.SetAsTimeStamp( dateTime, locale );
data.SetBinaryData( binaryData );
data.Clear( dataType );
```

### DataVect (parameter vector)

```cpp
uint32       dv.Size();
const Data&  dv.At( position );
const Text&  dv.AtAsText( position );
const FixPt& dv.AtAsNumber( position );
bool         dv.AtAsBoolean( position );
const BinaryData& dv.AtAsBinaryData( position );
void         dv.PushBack( data );      // for building SQL bind params
Data*        dv.PopBack();
void         dv.Clear();
```

### RowVect (SQL result rows)

```cpp
uint32          rv.Size();             // number of rows
const DataVect& rv.At( position );     // each row is a DataVect of columns
```

### FixPt (fixed-point number)

```cpp
fmx::FixPtUniquePtr num;
num->AssignInt( 42 );
num->AssignDouble( 3.14 );
num->AssignInt64( 9999999999LL );

int32  i = num->AsLong();
double d = num->AsFloat();
int64  l = num->AsLong64();
bool   b = num->AsBool();

num->Add( other, result );
num->Subtract( other, result );
num->Multiply( other, result );
num->Divide( other, result );
num->Negate();
```

### DateTime

```cpp
fmx::DateTimeUniquePtr dt;
dt->SetNormalizedDate( month, day, year );
dt->SetNormalizedTime( hour, minute, sec, usec );
dt->Now();

int16 year  = dt->GetYear();
int16 month = dt->GetMonth();
int16 day   = dt->GetDay();
int32 hour  = dt->GetHour();
int16 min   = dt->GetMinute();
int16 sec   = dt->GetSec();

bool leap = dt->IsLeapYear();
int16 dow = dt->DayOfWeek();
int16 doy = dt->DayOfYear();
```

### BinaryData (container fields)

Multi-stream container. Common stream types (QuadChar):
- `"FNAM"` -- filename
- `"SIZE"` -- image dimensions
- `"JPEG"`, `"PNGf"`, `"GIFf"` -- image data
- `"FILE"` -- raw file data
- `"ZLIB"` -- gzip-compressed data

```cpp
fmx::BinaryDataUniquePtr bd;
int32  count = bd->GetCount();
int32  index = bd->GetIndex( quadCharType );     // -1 if not found
uint32 size  = bd->GetSize( index );
bd->GetData( index, offset, amount, buffer );
bd->Add( quadCharType, amount, buffer );
bd->Remove( quadCharType );
bd->RemoveAll();

// Special accessors
bd->GetFNAMData( filepathText );
bd->AddFNAMData( filepathText );
bd->GetSIZEData( width, height );
bd->AddSIZEData( width, height );

// Streaming API (large data, v14+)
bd->AddBegin( quadCharType, &context );
bd->AddAppend( context, amount, buffer );
bd->AddFinish( context );
```

### QuadChar

```cpp
fmx::QuadCharUniquePtr qc( 'M', 'Y', 'P', 'l' );
char c = (*qc)[0];
bool eq = (*qc == otherQC);
```

### Locale

```cpp
fmx::LocaleUniquePtr locale( fmx::Locale::kType_ENG );
// Common: kType_ENG, kType_JPN, kType_FRE, kType_GER, kType_SPA, kType_Unicode_Raw, kType_System
```

### Compatibility Flags

```cpp
fmx::ExprEnv::kDisplayInAllDialogs   // show in all calc dialogs
fmx::ExprEnv::kMacCompatible
fmx::ExprEnv::kWinCompatible
fmx::ExprEnv::kServerCompatible
fmx::ExprEnv::kIOSCompatible
fmx::ExprEnv::kWebDirectCompatible
fmx::ExprEnv::kAllDeviceCompatible   // all of the above
fmx::ExprEnv::kFutureCompatible      // future platform compatible
```

### Error Codes

- `0` -- success
- `960` -- missing parameters (convention)
- `kPluginErrResult1` (1552) through `kPluginErrResult8` (1559) -- custom errors visible via `Get(LastExternalErrorDetail)`
- `kDoNotEnable` (-1) -- return from Init to disable plugin
- `100` -- returned by `FMX_SetToCurrentEnv` when no file is open

### Version Constants

```cpp
kCurrentExtnVersion = 76   // FM 22
k120ExtnVersion     = 50   // FM 12
k130ExtnVersion     = 52   // FM 13
k140ExtnVersion     = 53   // FM 14
k150ExtnVersion     = 56   // FM 15
k160ExtnVersion     = 57   // FM 16
k170ExtnVersion     = 59   // FM 17
k180ExtnVersion     = 60   // FM 18
k190ExtnVersion     = 62   // FM 19
k196ExtnVersion     = 70   // FM 19.6
k211ExtnVersion     = 72   // FM 21.1
```

---

## 5. SQL Capabilities

### Two SQL Methods

```cpp
// Structured results (RowVect) -- best for container data and typed results
env.ExecuteFileSQL( expression, filename, parameters, rowVectResult );

// Text results with custom separators -- best for SELECT text data
env.ExecuteFileSQLTextResult( expression, filename, parameters, dataResult, colSep, rowSep );
```

Both accept a free-form `Text` expression and a `DataVect` for bind parameters (`?` placeholders).

### Privileges vs Native ExecuteSQL()

- Native `ExecuteSQL()` is SELECT-only
- Plugin SDK APIs support **DML** (INSERT, UPDATE, DELETE)
- Plugin SDK APIs support **DDL** (ALTER, CREATE, DROP) via idle deferral
- Plugin APIs return structured typed results (RowVect) or custom separators
- Plugin can target different open databases via the `filename` parameter

### Parameterized Queries

The SDK fully supports bind parameters -- each `?` maps positionally to a `Data` object in the `DataVect`:

```cpp
fmx::DataVectUniquePtr sqlParams;

// Bind text parameter
fmx::DataUniquePtr param1;
param1->SetAsText( someText, someLocale );
sqlParams->PushBack( *param1 );

// Bind number parameter
fmx::DataUniquePtr param2;
param2->SetAsNumber( someFixPt );
sqlParams->PushBack( *param2 );

// Bind container parameter
fmx::DataUniquePtr param3;
param3->SetBinaryData( someBinaryData );
sqlParams->PushBack( *param3 );

// Execute: INSERT INTO t (name, age, photo) VALUES (?, ?, ?)
env.ExecuteFileSQLTextResult( *sql, *filename, *sqlParams, *result, '\t', 0x0D );
```

Mixed types (text + number + container) in a single statement are supported.

### DDL Deferral Pattern

DDL cannot execute synchronously inside a calculation context. The proven pattern (from BaseElements plugin):

1. **Detect** DDL by checking if SQL starts with ALTER/CREATE/DROP
2. **Store** the command in a global
3. **Execute** on next idle callback using `FMX_SetToCurrentEnv`

```cpp
// Global state
static fmx::TextUniquePtr g_ddl_expression;
static fmx::TextUniquePtr g_ddl_filename;
static bool g_ddl_pending = false;
static fmx::errcode g_ddl_error = 0;

// Detection
static bool IsDDLCommand( const fmx::Text& expression )
{
    fmx::TextUniquePtr alter, create, drop;
    alter->Assign( "ALTER" );
    create->Assign( "CREATE" );
    drop->Assign( "DROP" );
    return expression.FindIgnoringCase( *alter, 0 ) == 0 ||
           expression.FindIgnoringCase( *create, 0 ) == 0 ||
           expression.FindIgnoringCase( *drop, 0 ) == 0;
}

// In handler: defer DDL
if ( IsDDLCommand( *expression ) ) {
    g_ddl_expression->SetText( *expression );
    g_ddl_pending = true;
    return 0;  // immediate success, DDL runs later
}

// In idle handler: execute deferred DDL
static void Do_PluginIdle( fmx::ptrtype idleLevel, fmx::ptrtype )
{
    if ( idleLevel == kFMXT_Unsafe || !g_ddl_pending ) return;

    fmx::ExprEnvUniquePtr env;
    FMX_SetToCurrentEnv( &(*env) );
    fmx::DataVectUniquePtr params;
    fmx::DataUniquePtr result;
    g_ddl_error = env->ExecuteFileSQLTextResult(
        *g_ddl_expression, *g_ddl_filename, *params, *result, '\t', 0x0D );
    g_ddl_pending = false;
}
```

No transaction control is available. DDL is auto-committed. Provide a `GetLastDDLError()` function for the caller.

### Container Field Operations

**Read container via SQL:**

```cpp
fmx::RowVectUniquePtr rows;
env.ExecuteFileSQL( *sql, *filename, *params, *rows );
if ( rows->Size() > 0 ) {
    const fmx::Data& cell = rows->At(0).At(0);
    if ( cell.GetNativeType() == fmx::Data::kDTBinary )
        results.SetBinaryData( cell.GetBinaryData() );
}
```

**Write container via bind parameter:**

```cpp
// INSERT INTO t (ContainerField) VALUES (?)
fmx::DataUniquePtr containerParam;
containerParam->SetBinaryData( sourceBinaryData );
sqlParams->PushBack( *containerParam );
```

### BaseElements Plugin Insights

The BaseElements plugin (`BE_FileMakerSQL`) is a production-proven reference implementation:

- Uses `ExecuteFileSQLTextResult` for text results and `ExecuteFileSQL` for container retrieval
- **Intentionally omits parameterized query support** -- the `parameters` DataVect is always empty. This is a design choice (variadic bind parameters conflict with positional optional parameters), not an SDK limitation
- Container retrieval limited to single row, single column (returns `kInvalidFieldType` for multi-column container results)
- DDL deferral uses global `g_ddl_command` + `BESQLCommand::wait()` flag
- `is_ddl_command()` is a simple case-insensitive string prefix match

---

## 6. Build Configuration

### macOS (Xcode)

- Product type: Bundle (`.fmplugin`)
- C++ Standard: C++17
- Architecture: Universal (arm64 + x86_64)
- Link: `FMWrapper.framework`
- Headers: `Headers/FMWrapper/`

### Info.plist (required for macOS)

```xml
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN"
    "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleExecutable</key>
    <string>$(EXECUTABLE_NAME)</string>
    <key>CFBundleIdentifier</key>
    <string>$(PRODUCT_BUNDLE_IDENTIFIER)</string>
    <key>CFBundlePackageType</key>
    <string>FMXT</string>
    <key>CFBundleSignature</key>
    <string>PLID</string>
    <key>CFBundleVersion</key>
    <string>$(CURRENT_PROJECT_VERSION)</string>
</dict>
</plist>
```

**Critical:** `CFBundlePackageType` = `FMXT`, `CFBundleSignature` = your 4-char plugin ID.

### Linux (CMake)

```cmake
cmake_minimum_required(VERSION 3.16.0)
set(CMAKE_CXX_STANDARD 17)
project(YourPlugin VERSION 1.0.0)
add_compile_options(-m64 -fPIC -fexceptions -Wall)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../Headers)
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/../Libraries/Linux/${PLATFORM})
add_library(YourPlugin MODULE YourPlugin.cpp)
target_link_libraries(YourPlugin PRIVATE FMWrapper)
set_target_properties(YourPlugin PROPERTIES PREFIX "" SUFFIX ".fmx"
    BUILD_WITH_INSTALL_RPATH TRUE INSTALL_RPATH "/opt/FileMaker/lib")
```

### Windows (Visual Studio)

- Configuration: Dynamic Library (.dll)
- Extension: `.fmx` (32-bit) or `.fmx64` (64-bit)
- Link: `FMWrapper.lib`
- Runtime: Multi-threaded DLL (/MD)

### Unified Bundle Format

Single `.fmplugin` for all platforms:

```
YourPlugin.fmplugin/
    Contents/
        MacOS/
            YourPlugin              (macOS universal binary)
        Resources/
            Linux/
                YourPlugin.fmx      (Linux binary)
            Windows/
                YourPlugin.fmx      (Windows 32-bit)
                YourPlugin.fmx64    (Windows 64-bit)
        Info.plist
        PkgInfo                     ("FMXTxxxx" where xxxx = plugin ID)
```

### Code Signing

Required since FileMaker 18 for automatic loading. Server and iOS require signed plugins.

```bash
codesign --force --sign "Developer ID Application: Name (TEAMID)" \
    --options runtime YourPlugin.fmplugin
```

Sign after adding all platform binaries to the bundle.

---

## 7. Naming Conventions

- Prefix all functions/steps with 4-char plugin ID + underscore: `PLID_FunctionName`
- Function IDs: 100+ for functions, 200+ for script steps (unique within plugin, never change after deployment)
- Description format: `"type ahead words|Description text"`
- Options string: 11 chars, e.g., `"MYPl1nYYnnn"`

---

## 8. Minimal Complete Plugin

A plugin registering one function that returns "Hello, World!":

```cpp
#include "FMWrapper/FMXExtern.h"
#include "FMWrapper/FMXTypes.h"
#include "FMWrapper/FMXText.h"
#include "FMWrapper/FMXData.h"
#include "FMWrapper/FMXCalcEngine.h"

FMX_ExternCallPtr gFMX_ExternCallPtr( nullptr );
static const char* kPluginID = "HeLo";

static void CopyToBuffer( const char* src, fmx::unichar16* dest )
{
    while ( *src ) { *dest++ = static_cast<fmx::unichar16>( *src++ ); }
    *dest = 0;
}

static FMX_PROC(fmx::errcode) Do_Hello(
    short, const fmx::ExprEnv&, const fmx::DataVect&, fmx::Data& results )
{
    fmx::TextUniquePtr text;
    text->Assign( "Hello, World!", fmx::Text::kEncoding_UTF8 );
    fmx::LocaleUniquePtr locale( fmx::Locale::kType_ENG );
    results.SetAsText( *text, *locale );
    return 0;
}

static fmx::ptrtype Do_PluginInit( fmx::int16 version )
{
    const fmx::QuadCharUniquePtr pluginID( 'H', 'e', 'L', 'o' );
    fmx::TextUniquePtr name, definition, description;
    fmx::uint32 flags = fmx::ExprEnv::kDisplayInAllDialogs | fmx::ExprEnv::kFutureCompatible;

    name->Assign( "HeLo_Hello", fmx::Text::kEncoding_UTF8 );
    definition->Assign( "HeLo_Hello", fmx::Text::kEncoding_UTF8 );
    description->Assign( "Hello|Returns Hello, World!", fmx::Text::kEncoding_UTF8 );

    if ( fmx::ExprEnv::RegisterExternalFunctionEx(
            *pluginID, 100, *name, *definition, *description,
            0, 0, flags, Do_Hello ) == 0 )
        return kCurrentExtnVersion;

    return static_cast<fmx::ptrtype>( kDoNotEnable );
}

static void Do_PluginShutdown( fmx::int16 )
{
    const fmx::QuadCharUniquePtr pluginID( 'H', 'e', 'L', 'o' );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, 100 );
}

static void Do_GetString( fmx::uint32 whichString, fmx::uint32, fmx::uint32, fmx::unichar16* outBuffer )
{
    switch ( whichString )
    {
        case kFMXT_NameStr:      CopyToBuffer( "Hello Plugin", outBuffer ); break;
        case kFMXT_AppConfigStr: CopyToBuffer( "", outBuffer ); break;
        case kFMXT_OptionsStr:   CopyToBuffer( "HeLo1nnYnnn", outBuffer ); break;
        case kFMXT_HelpURLStr:   CopyToBuffer( "", outBuffer ); break;
    }
}

void FMX_ENTRYPT FMExternCallProc( FMX_ExternCallPtr pb )
{
    gFMX_ExternCallPtr = pb;
    switch ( pb->whichCall )
    {
        case kFMXT_Init:      pb->result = Do_PluginInit( pb->extnVersion ); break;
        case kFMXT_Shutdown:  Do_PluginShutdown( pb->extnVersion ); break;
        case kFMXT_GetString:
            Do_GetString( static_cast<fmx::uint32>( pb->parm1 ),
                          static_cast<fmx::uint32>( pb->parm2 ),
                          static_cast<fmx::uint32>( pb->parm3 ),
                          reinterpret_cast<fmx::unichar16*>( pb->result ) );
            break;
    }
}
```

---

## 9. Open Questions / Advanced Topics

- **Type mapping**: `Data::GetNativeType()` returns the FM type; SQL engine does implicit coercion to target column type
- **Binary blob size**: No documented SDK limit; `BinaryData::Add()` takes `uint32` (~4GB per stream); streaming API exists for large data
- **Transaction control**: No plugin API for transactions; SQL is auto-committed; `kGet_TransactionState` (v19.6) is read-only
- **Mixed bind parameters**: Supported -- `DataVect::PushBack` is type-agnostic
- **`FMX_SetToCurrentEnv` on Server**: Safe to call; returns error 100 with no files open but env still works
- **Variadic registration**: `maxArgs = -1` enables truly variadic functions (FM-limited parameter count)
- **DDL + transactions**: DDL executes as standalone auto-committed statement from idle; no rollback mechanism
