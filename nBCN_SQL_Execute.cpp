#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

// ============================================================================
// SQL_Execute ( sqlStatement ; { databaseName ; param1 ; param2 ; ... } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Execute( short /* funcId */, const fmx::ExprEnv& env,
                                         const fmx::DataVect& parms, fmx::Data& results )
{
    if ( parms.Size() < 1 )
        return 960;

    std::string sql = TextToString( parms.AtAsText( 0 ) );

    std::string dbName;
    fmx::uint32 paramStart = 1;
    if ( parms.Size() > 1 )
    {
        dbName = TextToString( parms.AtAsText( 1 ) );
        paramStart = 2;
    }

    fmx::ptrtype sessionId = env.SessionID();

    // Check if DDL -- must be deferred to idle
    if ( IsDDLCommand( sql ) )
    {
        DDLCommand cmd;
        cmd.sql = sql;
        cmd.databaseName = dbName;
        cmd.done = false;
        cmd.result = 0;

        {
            std::lock_guard<std::mutex> lock( g_session_mutex );
            SessionState& session = GetSessionState( sessionId );
            session.ddlQueue.push( cmd );
        }

        nlohmann::json response;
        response["status"] = "queued";
        response["message"] = "DDL command deferred to idle callback. Use SQL_DDLStatus() to check result.";
        response["sql"] = sql;
        SetTextResult( response.dump(), results );
        return 0;
    }

    // DML: execute immediately
    fmx::TextUniquePtr expression;
    StringToText( sql, *expression );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    fmx::DataVectUniquePtr sqlParams;
    BuildSQLParams( parms, paramStart, *sqlParams );

    fmx::DataUniquePtr result;
    fmx::errcode err = env.ExecuteFileSQLTextResult(
        *expression, *filename, *sqlParams, *result,
        static_cast<fmx::uint16>( '\t' ),
        static_cast<fmx::uint16>( 0x0D )
    );

    if ( err != 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = err;
        errJson["sql"] = sql;
        errJson["message"] = "DML execution failed";
        return SetErrorResult( errJson.dump(), results );
    }

    nlohmann::json response;
    response["status"] = "ok";
    response["sql"] = sql;
    SetTextResult( response.dump(), results );
    return 0;
}

// ============================================================================
// SQL_DDLStatus ()
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_DDLStatus( short /* funcId */, const fmx::ExprEnv& env,
                                           const fmx::DataVect& /* parms */, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();

    std::lock_guard<std::mutex> lock( g_session_mutex );
    SessionState& session = GetSessionState( sessionId );

    nlohmann::json response;
    response["done"] = session.lastDDLResult.done;
    response["error"] = session.lastDDLResult.result;
    response["sql"] = session.lastDDLResult.sql;
    response["pending"] = session.ddlQueue.size();

    SetTextResult( response.dump(), results );
    return 0;
}
