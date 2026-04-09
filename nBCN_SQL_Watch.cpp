#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

// ============================================================================
// SQL_Watch ( watchId ; sql ; scriptName ; { intervalSeconds ; databaseName } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Watch( short /* funcId */, const fmx::ExprEnv& env,
                                       const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 3 )
        return MapError( sessionId, 960 );

    std::string watchId = TextToString( parms.AtAsText( 0 ) );
    std::string sql = NormalizeSQL( TextToString( parms.AtAsText( 1 ) ) );
    std::string scriptName = TextToString( parms.AtAsText( 2 ) );

    int interval = 30;  // default 30 seconds
    if ( parms.Size() > 3 )
        interval = static_cast<int>( parms.AtAsNumber( 3 ).AsLong() );

    std::string dbName;
    if ( parms.Size() > 4 )
        dbName = TextToString( parms.AtAsText( 4 ) );

    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );

        WatchEntry watch;
        watch.watchId = watchId;
        watch.sql = sql;
        watch.scriptName = scriptName;
        watch.databaseName = dbName;
        watch.intervalSeconds = interval;
        watch.lastResultHash = "";
        watch.lastCheckTime = 0;

        session.watches[watchId] = watch;
    }

    nlohmann::json response;
    response["status"] = "ok";
    response["watchId"] = watchId;
    response["interval"] = interval;
    SetTextResult( response.dump(), results );
    return MapError( sessionId, 0 );
}

// ============================================================================
// SQL_Unwatch ( watchId )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Unwatch( short /* funcId */, const fmx::ExprEnv& env,
                                         const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 1 )
        return MapError( sessionId, 960 );

    std::string watchId = TextToString( parms.AtAsText( 0 ) );

    bool found = false;
    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        auto it = session.watches.find( watchId );
        if ( it != session.watches.end() )
        {
            session.watches.erase( it );
            found = true;
        }
    }

    nlohmann::json response;
    response["status"] = found ? "ok" : "not_found";
    response["watchId"] = watchId;
    SetTextResult( response.dump(), results );
    return MapError( sessionId, 0 );
}

// ============================================================================
// SQL_WatchList ()
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_WatchList( short /* funcId */, const fmx::ExprEnv& env,
                                           const fmx::DataVect& /* parms */, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    nlohmann::json arr = nlohmann::json::array();
    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );

        for ( const auto& [id, watch] : session.watches )
        {
            nlohmann::json w;
            w["watchId"] = watch.watchId;
            w["sql"] = watch.sql;
            w["scriptName"] = watch.scriptName;
            w["interval"] = watch.intervalSeconds;
            w["databaseName"] = watch.databaseName;
            arr.push_back( w );
        }
    }

    SetTextResult( arr.dump(), results );
    return MapError( sessionId, 0 );
}
