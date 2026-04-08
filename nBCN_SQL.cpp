#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

#include <string>

// ============================================================================
// Global State Definitions
// ============================================================================

FMX_ExternCallPtr gFMX_ExternCallPtr( nullptr );

int g_api_version = 0;
FMX_UChar g_app_type = 0;
bool g_schema_change_available = false;

std::mutex g_session_mutex;
std::map<fmx::ptrtype, SessionState> g_sessions;

// ============================================================================
// Session Helpers
// ============================================================================

SessionState& GetSessionState( fmx::ptrtype sessionId )
{
    // Caller must hold g_session_mutex
    return g_sessions[sessionId];
}

// ============================================================================
// GetString Handler
// ============================================================================

static void Do_GetString( fmx::uint32 whichString, fmx::uint32 /* winLangID */,
                           fmx::uint32 /* outBufferSize */, fmx::unichar16* outBuffer )
{
    switch ( whichString )
    {
        case kFMXT_NameStr:
            CopyToBuffer( kPluginName, outBuffer );
            break;
        case kFMXT_AppConfigStr:
        {
            std::string info = std::string( kCompanyName ) + "\n"
                             + kPluginName + "\n"
                             + kPluginDescription + "\n"
                             + "Version " + kPluginVersion;
            CopyToBuffer( info.c_str(), outBuffer );
            break;
        }
        case kFMXT_OptionsStr:
            CopyToBuffer( kPluginOptionsString, outBuffer );
            break;
        case kFMXT_HelpURLStr:
            CopyToBuffer( "https://www.ntwk.es/help/nbcn_sql_plugin=", outBuffer );
            break;
    }
}

// ============================================================================
// Init Handler
// ============================================================================

static fmx::ptrtype Do_PluginInit( FMX_ExternCallPtr pb )
{
    g_api_version = pb->extnVersion;
    g_app_type = static_cast<FMX_UChar>( pb->parm1 );
    g_schema_change_available = ( g_api_version >= 75 );  // FM 21.1+ (API 75)

    RegisterAllFunctions( static_cast<fmx::int16>( g_api_version ) );

    return kCurrentExtnVersion;
}

// ============================================================================
// Shutdown Handler
// ============================================================================

static void Do_PluginShutdown( FMX_ExternCallPtr pb )
{
    UnregisterAllFunctions( static_cast<fmx::int16>( pb->extnVersion ) );

    std::lock_guard<std::mutex> lock( g_session_mutex );
    g_sessions.clear();
}

// ============================================================================
// Session Shutdown Handler
// ============================================================================

static void Do_SessionShutdown( fmx::ptrtype sessionID )
{
    std::lock_guard<std::mutex> lock( g_session_mutex );
    g_sessions.erase( sessionID );
}

// ============================================================================
// File Shutdown Handler
// ============================================================================

static void Do_FileShutdown( fmx::ptrtype /* sessionID */, fmx::ptrtype /* fileID */ )
{
    // File-level cleanup could invalidate caches for the closed file.
    // For now, no action -- caches are per-session and cleared on session shutdown.
}

// ============================================================================
// Schema Change Handler (FM 21.1+, server scripting only)
// ============================================================================

static void Do_SchemaChange( FMX_ExternCallPtr pb )
{
    if ( !g_schema_change_available )
        return;

    // parm2 = pointer to JSON UTF-8 string, parm3 = length
    const char* jsonUTF8 = reinterpret_cast<const char*>( pb->parm2 );
    size_t len = static_cast<size_t>( pb->parm3 );

    if ( !jsonUTF8 || len == 0 )
        return;

    std::string payload( jsonUTF8, len );

    // Try to extract affected table name from JSON payload
    std::string tableName;
    try
    {
        auto j = nlohmann::json::parse( payload );
        if ( j.contains( "table" ) )
            tableName = j["table"].get<std::string>();
        else if ( j.contains( "catalog" ) )
            tableName = j["catalog"].get<std::string>();
    }
    catch ( ... )
    {
        // Parse failure: invalidate all caches as fallback
    }

    std::lock_guard<std::mutex> lock( g_session_mutex );
    for ( auto& [sid, session] : g_sessions )
    {
        if ( !tableName.empty() )
        {
            session.cache.invalidateByTable( tableName );
            // Invalidate field metadata cache for this table
            for ( auto it = session.fieldMetadataCache.begin();
                  it != session.fieldMetadataCache.end(); )
            {
                if ( it->first.find( tableName ) != std::string::npos )
                    it = session.fieldMetadataCache.erase( it );
                else
                    ++it;
            }
        }
        else
        {
            session.cache.invalidateAll();
            session.fieldMetadataCache.clear();
        }
    }
}

// ============================================================================
// Idle Handler
// ============================================================================

static void Do_PluginIdle( fmx::ptrtype idleLevel, fmx::ptrtype sessionID )
{
    if ( idleLevel == kFMXT_Unsafe )
        return;

    std::lock_guard<std::mutex> lock( g_session_mutex );

    auto it = g_sessions.find( sessionID );
    if ( it == g_sessions.end() )
        return;

    SessionState& session = it->second;

    // --- Drain DDL queue for this session ---
    while ( !session.ddlQueue.empty() )
    {
        DDLCommand& cmd = session.ddlQueue.front();

        fmx::ExprEnvUniquePtr env;
        FMX_SetToCurrentEnv( &(*env) );

        fmx::TextUniquePtr expression;
        StringToText( cmd.sql, *expression );

        fmx::TextUniquePtr filename;
        if ( !cmd.databaseName.empty() )
            StringToText( cmd.databaseName, *filename );

        fmx::DataVectUniquePtr params;
        fmx::DataUniquePtr result;

        cmd.result = env->ExecuteFileSQLTextResult(
            *expression, *filename, *params, *result,
            static_cast<fmx::uint16>( '\t' ),
            static_cast<fmx::uint16>( 0x0D )
        );
        cmd.done = true;

        // Keep last result for DDLStatus, then pop
        session.lastDDLResult = cmd;
        session.lastDDLError = cmd.result;
        session.ddlQueue.pop();
    }

    // --- Poll watched queries for this session ---
    time_t now = time( nullptr );
    for ( auto& [watchId, watch] : session.watches )
    {
        if ( now - watch.lastCheckTime < watch.intervalSeconds )
            continue;

        watch.lastCheckTime = now;

        // Execute the watched query
        fmx::ExprEnvUniquePtr env;
        FMX_SetToCurrentEnv( &(*env) );

        fmx::TextUniquePtr expression;
        StringToText( watch.sql, *expression );

        fmx::TextUniquePtr filename;
        if ( !watch.databaseName.empty() )
            StringToText( watch.databaseName, *filename );

        fmx::DataVectUniquePtr params;
        fmx::DataUniquePtr result;

        fmx::errcode err = env->ExecuteFileSQLTextResult(
            *expression, *filename, *params, *result,
            static_cast<fmx::uint16>( '\t' ),
            static_cast<fmx::uint16>( 0x0D )
        );

        if ( err != 0 )
            continue;

        std::string currentResult = TextToString( result->GetAsText() );

        // Simple hash-based change detection
        char hashBuf[20];
        uint64_t h = 14695981039346656037ULL;
        for ( char c : currentResult )
        {
            h ^= static_cast<uint64_t>( static_cast<unsigned char>( c ) );
            h *= 1099511628211ULL;
        }
        snprintf( hashBuf, sizeof(hashBuf), "%016llx",
                  static_cast<unsigned long long>( h ) );
        std::string currentHash( hashBuf );

        if ( !watch.lastResultHash.empty() && currentHash != watch.lastResultHash )
        {
            // Result changed -- trigger FileMaker script
            fmx::TextUniquePtr scriptFile;  // empty = current file
            fmx::TextUniquePtr scriptName;
            StringToText( watch.scriptName, *scriptName );

            fmx::DataUniquePtr scriptParam;
            fmx::TextUniquePtr paramText;
            nlohmann::json payload;
            payload["watchId"] = watchId;
            payload["result"] = currentResult;
            StringToText( payload.dump(), *paramText );
            scriptParam->SetAsText( *paramText, scriptParam->GetLocale() );

            FMX_StartScript( &(*scriptFile), &(*scriptName),
                             kFMXT_Resume, &(*scriptParam) );
        }

        watch.lastResultHash = currentHash;
    }
}

// ============================================================================
// Entry Point
// ============================================================================

void FMX_ENTRYPT FMExternCallProc( FMX_ExternCallPtr pb )
{
    gFMX_ExternCallPtr = pb;

    switch ( pb->whichCall )
    {
        case kFMXT_Init:
            pb->result = Do_PluginInit( pb );
            break;

        case kFMXT_Idle:
            Do_PluginIdle( pb->parm1, pb->parm2 );
            break;

        case kFMXT_Shutdown:
            Do_PluginShutdown( pb );
            break;

        case kFMXT_GetString:
            Do_GetString(
                static_cast<fmx::uint32>( pb->parm1 ),
                static_cast<fmx::uint32>( pb->parm2 ),
                static_cast<fmx::uint32>( pb->parm3 ),
                reinterpret_cast<fmx::unichar16*>( pb->result )
            );
            break;

        case kFMXT_SessionShutdown:
            Do_SessionShutdown( pb->parm2 );
            break;

        case kFMXT_FileShutdown:
            Do_FileShutdown( pb->parm2, pb->parm3 );
            break;

        case kFMXT_SchemaChange:
            Do_SchemaChange( pb );
            break;
    }
}
