#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

// ============================================================================
// SQL_Batch ( jsonStatements ; { databaseName ; stopOnError } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Batch( short /* funcId */, const fmx::ExprEnv& env,
                                       const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 1 )
        return MapError( sessionId, 960 );

    std::string jsonInput = TextToString( parms.AtAsText( 0 ) );

    std::string dbName;
    if ( parms.Size() > 1 )
        dbName = TextToString( parms.AtAsText( 1 ) );

    bool stopOnError = false;
    if ( parms.Size() > 2 )
        stopOnError = parms.AtAsBoolean( 2 );

    // Parse JSON array of statements
    nlohmann::json statements;
    try
    {
        statements = nlohmann::json::parse( jsonInput );
    }
    catch ( const nlohmann::json::exception& e )
    {
        nlohmann::json errJson;
        errJson["error"] = -1;
        errJson["message"] = std::string( "Invalid JSON: " ) + e.what();
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, -1 );
    }

    if ( !statements.is_array() )
    {
        nlohmann::json errJson;
        errJson["error"] = -1;
        errJson["message"] = "Expected JSON array of SQL statements";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, -1 );
    }

    nlohmann::json batchResults = nlohmann::json::array();
    int executed = 0;
    int failed = 0;

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    for ( const auto& item : statements )
    {
        std::string sql;
        if ( item.is_string() )
            sql = item.get<std::string>();
        else if ( item.is_object() && item.contains( "sql" ) )
            sql = item["sql"].get<std::string>();
        else
        {
            nlohmann::json r;
            r["ok"] = false;
            r["error"] = "Invalid statement format";
            batchResults.push_back( r );
            ++failed;
            if ( stopOnError ) break;
            continue;
        }

        // DDL must be deferred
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

            nlohmann::json r;
            r["ok"] = true;
            r["status"] = "queued";
            r["sql"] = sql;
            batchResults.push_back( r );
            ++executed;
            continue;
        }

        // Execute DML/SELECT
        fmx::TextUniquePtr expression;
        StringToText( sql, *expression );

        fmx::DataVectUniquePtr sqlParams;
        fmx::DataUniquePtr result;

        fmx::errcode err = env.ExecuteFileSQLTextResult(
            *expression, *filename, *sqlParams, *result,
            static_cast<fmx::uint16>( '\t' ),
            static_cast<fmx::uint16>( 0x0D )
        );

        nlohmann::json r;
        if ( err == 0 )
        {
            r["ok"] = true;
            r["sql"] = sql;
            ++executed;
        }
        else
        {
            r["ok"] = false;
            r["error"] = err;
            r["sql"] = sql;
            ++failed;
            if ( stopOnError ) break;
        }
        batchResults.push_back( r );
    }

    nlohmann::json response;
    response["results"] = batchResults;
    response["executed"] = executed;
    response["failed"] = failed;

    SetTextResult( response.dump(), results );
    return MapError( sessionId, ( failed > 0 ) ? fmx::ExprEnv::kPluginErrResult1 : 0 );
}
