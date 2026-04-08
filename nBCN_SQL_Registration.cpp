#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

// ============================================================================
// Helper: register a single external function
// ============================================================================

static fmx::errcode RegFunc( const fmx::QuadChar& pluginID,
                              short funcId,
                              const char* funcName,
                              const char* prototype,
                              const char* description,
                              short minArgs, short maxArgs,
                              fmx::uint32 flags,
                              fmx::ExtPluginType funcPtr )
{
    fmx::TextUniquePtr name, def, desc;
    name->Assign( funcName, fmx::Text::kEncoding_UTF8 );
    def->Assign( prototype, fmx::Text::kEncoding_UTF8 );
    desc->Assign( description, fmx::Text::kEncoding_UTF8 );

    return fmx::ExprEnv::RegisterExternalFunctionEx(
        pluginID, funcId, *name, *def, *desc,
        minArgs, maxArgs, flags, funcPtr
    );
}

// ============================================================================
// RegisterAllFunctions
// ============================================================================

void RegisterAllFunctions( fmx::int16 version )
{
    const fmx::QuadCharUniquePtr pluginID(
        kPluginID[0], kPluginID[1], kPluginID[2], kPluginID[3]
    );

    fmx::uint32 flags = fmx::ExprEnv::kDisplayInAllDialogs
                       | fmx::ExprEnv::kFutureCompatible;

    // ------------------------------------------------------------------
    // Core Query functions (always registered)
    // ------------------------------------------------------------------

    RegFunc( *pluginID, kFunc_SQL_Query,
             "SQL_Query",
             "SQL_Query( sqlStatement ; { databaseName ; param1 ; param2 ; ... } )",
             "SQL Query|SELECT with JSON array output, parameterized, variadic bind params",
             1, -1, flags, Do_SQL_Query );

    RegFunc( *pluginID, kFunc_SQL_QueryRaw,
             "SQL_QueryRaw",
             "SQL_QueryRaw( sqlStatement ; columnSeparator ; rowSeparator ; { databaseName } )",
             "SQL QueryRaw|Legacy separator-delimited output for backward compatibility",
             3, 4, flags, Do_SQL_QueryRaw );

    RegFunc( *pluginID, kFunc_SQL_QueryPage,
             "SQL_QueryPage",
             "SQL_QueryPage( sql ; pageSize ; offset ; { databaseName ; params... } )",
             "SQL QueryPage|Paginated SELECT via OFFSET/FETCH FIRST",
             3, -1, flags, Do_SQL_QueryPage );

    RegFunc( *pluginID, kFunc_SQL_QueryCached,
             "SQL_QueryCached",
             "SQL_QueryCached( sql ; ttlSeconds ; { databaseName ; params... } )",
             "SQL QueryCached|SELECT with in-memory LRU cache",
             2, -1, flags, Do_SQL_QueryCached );

    // ------------------------------------------------------------------
    // Execute / DDL
    // ------------------------------------------------------------------

    RegFunc( *pluginID, kFunc_SQL_Execute,
             "SQL_Execute",
             "SQL_Execute( sqlStatement ; { databaseName ; param1 ; param2 ; ... } )",
             "SQL Execute|DDL/DML: CREATE, ALTER, DROP, TRUNCATE, INSERT, UPDATE, DELETE",
             1, -1, flags, Do_SQL_Execute );

    RegFunc( *pluginID, kFunc_SQL_DDLStatus,
             "SQL_DDLStatus",
             "SQL_DDLStatus",
             "SQL DDLStatus|Returns status/error of last deferred DDL command",
             0, 0, flags, Do_SQL_DDLStatus );

    // ------------------------------------------------------------------
    // Batch / Import
    // ------------------------------------------------------------------

    RegFunc( *pluginID, kFunc_SQL_Batch,
             "SQL_Batch",
             "SQL_Batch( jsonStatements ; { databaseName ; stopOnError } )",
             "SQL Batch|Execute JSON array of SQL statements sequentially",
             1, 3, flags, Do_SQL_Batch );

    RegFunc( *pluginID, kFunc_SQL_Import,
             "SQL_Import",
             "SQL_Import( data ; tableName ; format ; { optionsJson } )",
             "SQL Import|Bulk insert CSV/JSON/NDJSON",
             3, 4, flags, Do_SQL_Import );

    // ------------------------------------------------------------------
    // Container
    // ------------------------------------------------------------------

    RegFunc( *pluginID, kFunc_SQL_QueryContainer,
             "SQL_QueryContainer",
             "SQL_QueryContainer( sql ; format ; { databaseName ; params... } )",
             "SQL QueryContainer|Returns first container value from result set as binary",
             2, -1, flags, Do_SQL_QueryContainer );

    // ------------------------------------------------------------------
    // Schema
    // ------------------------------------------------------------------

    RegFunc( *pluginID, kFunc_SQL_Tables,
             "SQL_Tables",
             "SQL_Tables( { databaseName } )",
             "SQL Tables|JSON array of table metadata from FileMaker_Tables",
             0, 1, flags, Do_SQL_Tables );

    RegFunc( *pluginID, kFunc_SQL_Columns,
             "SQL_Columns",
             "SQL_Columns( tableName ; { databaseName } )",
             "SQL Columns|JSON array of field metadata from FileMaker_Fields",
             1, 2, flags, Do_SQL_Columns );

    // ------------------------------------------------------------------
    // Cache Management
    // ------------------------------------------------------------------

    RegFunc( *pluginID, kFunc_SQL_CacheInvalidate,
             "SQL_CacheInvalidate",
             "SQL_CacheInvalidate( { pattern } )",
             "SQL CacheInvalidate|Invalidate cache entries matching pattern",
             0, 1, flags, Do_SQL_CacheInvalidate );

    RegFunc( *pluginID, kFunc_SQL_CacheStats,
             "SQL_CacheStats",
             "SQL_CacheStats",
             "SQL CacheStats|Cache statistics: entries, hits, misses, size",
             0, 0, flags, Do_SQL_CacheStats );

    RegFunc( *pluginID, kFunc_SQL_CacheConfig,
             "SQL_CacheConfig",
             "SQL_CacheConfig( { maxBytesPerSession ; defaultTTLSeconds } )",
             "SQL CacheConfig|Configure per-session LRU cache limits",
             0, 2, flags, Do_SQL_CacheConfig );

    // ------------------------------------------------------------------
    // Reactive Queries
    // ------------------------------------------------------------------

    RegFunc( *pluginID, kFunc_SQL_Watch,
             "SQL_Watch",
             "SQL_Watch( watchId ; sql ; scriptName ; { intervalSeconds ; databaseName } )",
             "SQL Watch|Register a polling query that triggers a script on change",
             3, 5, flags, Do_SQL_Watch );

    RegFunc( *pluginID, kFunc_SQL_Unwatch,
             "SQL_Unwatch",
             "SQL_Unwatch( watchId )",
             "SQL Unwatch|Remove a watch",
             1, 1, flags, Do_SQL_Unwatch );

    RegFunc( *pluginID, kFunc_SQL_WatchList,
             "SQL_WatchList",
             "SQL_WatchList",
             "SQL WatchList|JSON list of active watches",
             0, 0, flags, Do_SQL_WatchList );

    // ------------------------------------------------------------------
    // Version / Utility (always registered)
    // ------------------------------------------------------------------

    RegFunc( *pluginID, kFunc_SQL_Version,
             "SQL_Version",
             "SQL_Version",
             "SQL Version|Plugin version, build date, FM version, active features",
             0, 0, flags, Do_SQL_Version );

    // ------------------------------------------------------------------
    // Error Tracking
    // ------------------------------------------------------------------

    RegFunc( *pluginID, kFunc_SQL_LastError,
             "SQL_LastError",
             "SQL_LastError",
             "SQL Error|Returns the error code from the last SQL_ function call",
             0, 0, flags, Do_SQL_LastError );

    RegFunc( *pluginID, kFunc_SQL_LastDDLError,
             "SQL_LastDDLError",
             "SQL_LastDDLError",
             "SQL Error|Returns the error code from the last DDL operation",
             0, 0, flags, Do_SQL_LastError );

    // ------------------------------------------------------------------
    // Timing-dependent functions (FM 19.6+, API >= 68)
    // ------------------------------------------------------------------

    if ( version >= 68 )
    {
        RegFunc( *pluginID, kFunc_SQL_QueryTimed,
                 "SQL_QueryTimed",
                 "SQL_QueryTimed( sql ; { databaseName ; params... } )",
                 "SQL QueryTimed|SELECT with microsecond execution timing",
                 1, -1, flags, Do_SQL_QueryTimed );

        RegFunc( *pluginID, kFunc_SQL_LastProfile,
                 "SQL_LastProfile",
                 "SQL_LastProfile",
                 "SQL LastProfile|Last query execution details (timing, rows, SQL)",
                 0, 0, flags, Do_SQL_LastProfile );

        RegFunc( *pluginID, kFunc_SQL_Analyze,
                 "SQL_Analyze",
                 "SQL_Analyze( sql ; { databaseName } )",
                 "SQL Analyze|Pseudo-EXPLAIN: table metadata, row estimates, index hints",
                 1, 2, flags, Do_SQL_Analyze );
    }

    // ------------------------------------------------------------------
    // Script Step for DDL (FM 16+, API >= 57)
    // ------------------------------------------------------------------

    if ( version >= 57 )
    {
        fmx::TextUniquePtr stepName, stepDef, stepDesc;
        stepName->Assign( "SQL_ExecuteDDL", fmx::Text::kEncoding_UTF8 );
        stepDef->Assign(
            "<PluginStep>"
            "<Parameter Type=\"target\" Label=\"Result\" ShowInLine=\"true\"/>"
            "<Parameter Type=\"calc\" DataType=\"text\" ShowInline=\"true\" Label=\"SQL Statement\" ID=\"0\"/>"
            "<Parameter Type=\"calc\" DataType=\"text\" ShowInline=\"false\" Label=\"Database Name\" ID=\"1\"/>"
            "</PluginStep>",
            fmx::Text::kEncoding_UTF8
        );
        stepDesc->Assign( "SQL ExecuteDDL|Execute a DDL statement (CREATE, ALTER, DROP, TRUNCATE) with deferred execution",
                          fmx::Text::kEncoding_UTF8 );

        fmx::ExprEnv::RegisterScriptStep( *pluginID, kStep_SQL_ExecuteDDL,
                                           *stepName, *stepDef, *stepDesc,
                                           flags, Do_SQL_Execute );
    }
}

// ============================================================================
// UnregisterAllFunctions
// ============================================================================

void UnregisterAllFunctions( fmx::int16 version )
{
    const fmx::QuadCharUniquePtr pluginID(
        kPluginID[0], kPluginID[1], kPluginID[2], kPluginID[3]
    );

    // Core functions (always registered)
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Query );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_QueryRaw );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_QueryPage );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_QueryCached );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Execute );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_DDLStatus );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Batch );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Import );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_QueryContainer );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Tables );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Columns );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_CacheInvalidate );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_CacheStats );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_CacheConfig );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Watch );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Unwatch );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_WatchList );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Version );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_LastError );
    fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_LastDDLError );

    // Timing-dependent (FM 19.6+)
    if ( version >= 68 )
    {
        fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_QueryTimed );
        fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_LastProfile );
        fmx::ExprEnv::UnRegisterExternalFunction( *pluginID, kFunc_SQL_Analyze );
    }

    // Script step (FM 16+)
    if ( version >= 57 )
    {
        fmx::ExprEnv::UnRegisterScriptStep( *pluginID, kStep_SQL_ExecuteDDL );
    }
}
