# FileMaker Plugin SDK — Introspection Notes

Research notes on which resources of a FileMaker file can be introspected from a
plugin, and which mechanisms each resource requires. Includes findings from static
analysis of a third-party compiled plugin (Genie.fmplugin) for comparison.

---

## Mechanisms available to a FileMaker plugin

### 1. `ExecuteFileSQL` — SQL virtual tables

`ExprEnv::ExecuteFileSQL(expression, filename, params, rowVect)`

The `filename` argument can be left empty to target the current open file, or set
to any open file name for cross-file queries. FileMaker exposes two read-only
virtual tables through this API:

#### `FileMaker_Tables`

```sql
SELECT TableName, TableId, BaseTableName, BaseFileName, ModCount
FROM FileMaker_Tables
ORDER BY TableName
```

Returns every **table occurrence** in the Relationships Graph, including the base
table and source file each occurrence resolves to.

| Column          | Description                                      |
|-----------------|--------------------------------------------------|
| `TableName`     | Table occurrence name (as shown in the graph)    |
| `TableId`       | Internal numeric ID of the occurrence            |
| `BaseTableName` | Name of the underlying base table                |
| `BaseFileName`  | Source file for externally-sourced tables        |
| `ModCount`      | Schema modification counter                      |

#### `FileMaker_Fields`

```sql
SELECT FieldName, FieldType, FieldId, FieldClass, FieldReps, ModCount
FROM FileMaker_Fields
WHERE TableName = ?
ORDER BY FieldName
```

Returns every **field** in a given table occurrence.

| Column       | Description                                          |
|--------------|------------------------------------------------------|
| `FieldName`  | Internal field name                                  |
| `FieldType`  | `TEXT`, `NUMBER`, `DATE`, `TIME`, `TIMESTAMP`, `CONTAINER` |
| `FieldId`    | Internal numeric field ID                            |
| `FieldClass` | `Normal`, `Summary`, or `Calculated`                 |
| `FieldReps`  | Repetition count                                     |
| `ModCount`   | Schema modification counter                          |

> **Limit:** These are the only two virtual tables FileMaker exposes. There are no
> system tables for layouts, scripts, value lists, relationships, or privilege sets.

---

### 2. `Evaluate()` — FileMaker Design Functions

`ExprEnv::Evaluate(expression, result)`

A plugin can call any FileMaker calculation as a string. FileMaker ships a set of
**Design Functions** that return schema metadata as newline-delimited text values.
No special SDK version is required beyond `FM_ExprEnv_Evaluate`.

| Calculation                         | Returns                                     |
|-------------------------------------|---------------------------------------------|
| `LayoutNames("")`                   | All layout names in the current file        |
| `ScriptNames("")`                   | All script names                            |
| `ValueListNames("")`                | All value list names                        |
| `TableNames`                        | Table occurrence names                      |
| `BaseTableNames`                    | Base table names                            |
| `GetFieldsOnLayout("LayoutName")`   | Fields placed on a specific layout          |
| `LayoutIDs("")`                     | Numeric IDs for all layouts                 |
| `ScriptIDs("")`                     | Numeric IDs for all scripts                 |
| `ValueListIDs("")`                  | Numeric IDs for all value lists             |

The file name can be passed as the first argument to query other open files, e.g.
`LayoutNames("OtherFile")`.

---

### 3. `EvaluateGetFunction()` — Runtime / session context

`ExprEnv::EvaluateGetFunction(kGet_xxx, result)`

Exposes every FileMaker `Get()` function. Useful values for file-level context:

| Constant                         | Equivalent `Get()`               | Returns                          |
|----------------------------------|----------------------------------|----------------------------------|
| `kGet_FileName`                  | `Get(FileName)`                  | Current file name                |
| `kGet_FilePath`                  | `Get(FilePath)`                  | Full file path                   |
| `kGet_FileSize`                  | `Get(FileSize)`                  | File size in bytes               |
| `kGet_LayoutCount`               | `Get(LayoutCount)`               | Total number of layouts          |
| `kGet_LayoutName`                | `Get(LayoutName)`                | Active layout name               |
| `kGet_LayoutTableName`           | `Get(LayoutTableName)`           | Table context of active layout   |
| `kGet_TotalRecordCount`          | `Get(TotalRecordCount)`          | Total records in found set       |
| `kGet_AccountName`               | `Get(AccountName)`               | Logged-in account name           |
| `kGet_CurrentPrivilegeSetName`   | `Get(CurrentPrivilegeSetName)`   | Active privilege set             |
| `kGet_OpenDataFileInfo`          | `Get(OpenDataFileInfo)`          | All open files info              |
| `kGet_InstalledFMPluginsAsJSON`  | `Get(InstalledFMPluginsAsJSON)`  | Installed plugins (JSON)         |

---

## What cannot be introspected via the Plugin SDK alone

| Resource              | Workaround used by third-party plugins                    |
|-----------------------|-----------------------------------------------------------|
| Script **content**    | macOS Accessibility API on the Script Workspace window    |
| Custom function **definitions** | Clipboard XML (`com.claris.filemaker.customFunction` pasteboard flavor) |
| Layout **object XML** | Clipboard XML (`fmxmlsnippet LayoutObjectList`) after copy in Layout mode |
| Relationships         | Inferred from DDR clipboard XML; no direct SDK API        |
| Privilege sets (list) | Only the current user's set is readable via `Get()`       |
| Accounts (list)       | No SDK access                                             |

---

## Findings from Genie.fmplugin (static analysis)

A binary analysis of `Genie.fmplugin` confirms the patterns above and reveals the
full set of techniques a production plugin uses to work around SDK limitations:

### FM SDK calls used

```
FM_ExprEnv_Evaluate
FM_ExprEnv_EvaluateGetFunction
FM_ExprEnv_ExecuteFileSQL
FM_ExprEnv_FileID
FM_ExprEnv_SessionID
FM_ExprEnv_RegisterExternalFunction / RegisterExternalFunctionEx / UnRegisterExternalFunction
FM_Data_*  /  FM_DataVect_*  /  FM_RowVect_*  /  FM_Text_*
```

`FM_ExprEnv_ExecuteFileSQLTextResult` is **not** used — Genie uses the typed
`RowVect` variant exclusively.

### SQL queries embedded in the binary

```sql
SELECT TableName, TableId FROM FileMaker_Tables ORDER BY TableName
SELECT FieldName, FieldClass, FieldId, FieldType FROM FileMaker_Fields WHERE TableName = ? ORDER BY FieldName
```

No other virtual tables are queried.

### Design Function calls embedded in the binary

```
LayoutNames("")
ScriptNames("")
ValueListNames("")
TableNames
BaseTableNames
GetFieldsOnLayout("%@")
```

These are passed as strings to `FM_ExprEnv_Evaluate`.

### Out-of-SDK mechanisms

| Technique              | Used for                                                  |
|------------------------|-----------------------------------------------------------|
| macOS Accessibility API (`AXUIElementCopyAttributeValue`, etc.) | Reading script steps live from the Script Workspace window. Requires the user to grant Accessibility permission to FileMaker in System Settings. |
| `NSPasteboard` / clipboard (`com.claris.filemaker.customFunction`) | Importing custom function definitions by opening the Custom Functions dialog, triggering Select All + Copy, then reading the FM-private pasteboard flavor. |
| `NSPasteboard` / clipboard (`fmxmlsnippet LayoutObjectList`) | Reading selected layout objects as FileMaker XML after a user copy in Layout mode. |
| `NSPasteboard` / clipboard (`fmxmlsnippet FMObjectList`) | Reading script step XML from Script Workspace after a programmatic copy. |
| `FMX_StartScript` callback | Triggering helper scripts inside FileMaker to gather metadata that is only available inside a running calculation context. |

---

## Quick reference — resource vs. mechanism

| Resource                  | `ExecuteFileSQL` | `Evaluate()` | `EvaluateGetFunction()` | AX / Clipboard |
|---------------------------|:----------------:|:------------:|:-----------------------:|:--------------:|
| Table occurrences         | ✓                |              |                         |                |
| Base tables               | ✓                | ✓            |                         |                |
| Fields                    | ✓                |              |                         |                |
| Layout names              |                  | ✓            | ✓                       |                |
| Fields on a layout        |                  | ✓            |                         |                |
| Script names              |                  | ✓            |                         |                |
| Script content/steps      |                  |              |                         | AX             |
| Value list names          |                  | ✓            |                         |                |
| Custom function defs.     |                  |              |                         | Clipboard      |
| Layout object XML         |                  |              |                         | Clipboard      |
| Relationships             |                  |              |                         | Clipboard (DDR)|
| File name / path / size   |                  |              | ✓                       |                |
| Active account / privilege|                  |              | ✓                       |                |
| Open files list           |                  |              | ✓                       |                |
