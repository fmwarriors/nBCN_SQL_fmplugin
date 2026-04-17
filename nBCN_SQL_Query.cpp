#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

// ============================================================================
// SQL_Query ( sqlStatement ; { databaseName ; param1 ; param2 ; ... } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Query( short /* funcId */, const fmx::ExprEnv& env,
                                       const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 1 )
        return MapError( sessionId, 960 );

    std::string sql = NormalizeSQL( TextToString( parms.AtAsText( 0 ) ) );

    // Optional databaseName (param index 1)
    std::string dbName;
    fmx::uint32 paramStart = 1;
    if ( parms.Size() > 1 )
    {
        dbName = TextToString( parms.AtAsText( 1 ) );
        paramStart = 2;
    }

    // Build SQL bind parameters from remaining args
    fmx::TextUniquePtr expression;
    StringToText( sql, *expression );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    fmx::DataVectUniquePtr sqlParams;
    BuildSQLParams( parms, paramStart, *sqlParams );

    // Execute via RowVect path for typed results
    fmx::RowVectUniquePtr rows;
    fmx::errcode err = env.ExecuteFileSQL( *expression, *filename, *sqlParams, *rows );

    if ( err != 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = err;
        errJson["sql"] = sql;
        errJson["message"] = "ExecuteFileSQL failed";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, err );
    }

    // Resolve column names from field metadata cache
    std::vector<std::string> columnNames = GetColumnNamesForQuery( sql, dbName, sessionId, env );

    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );

        // Store profiling data
        session.lastProfile.sql = sql;
        session.lastProfile.rows = rows->Size();
        session.lastProfile.cached = false;
        session.lastProfile.execution_us = 0;
    }

    // Serialize to JSON
    nlohmann::json jsonResult = RowVectToJSON( *rows, columnNames );
    SetTextResult( jsonResult.dump(), results );

    return MapError( sessionId, 0 );
}

// ============================================================================
// SQL_QueryRaw ( sqlStatement ; columnSeparator ; rowSeparator ; { databaseName } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_QueryRaw( short /* funcId */, const fmx::ExprEnv& env,
                                          const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 3 )
        return MapError( sessionId, 960 );

    std::string sql = NormalizeSQL( TextToString( parms.AtAsText( 0 ) ) );
    std::string colSepStr = TextToString( parms.AtAsText( 1 ) );
    std::string rowSepStr = TextToString( parms.AtAsText( 2 ) );

    fmx::uint16 colSep = colSepStr.empty() ? '\t' : static_cast<fmx::uint16>( colSepStr[0] );
    fmx::uint16 rowSep = rowSepStr.empty() ? 0x0D : static_cast<fmx::uint16>( rowSepStr[0] );

    std::string dbName;
    if ( parms.Size() > 3 )
        dbName = TextToString( parms.AtAsText( 3 ) );

    fmx::TextUniquePtr expression;
    StringToText( sql, *expression );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    fmx::DataVectUniquePtr sqlParams;
    fmx::DataUniquePtr result;

    fmx::errcode err = env.ExecuteFileSQLTextResult(
        *expression, *filename, *sqlParams, *result, colSep, rowSep );

    if ( err != 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = err;
        errJson["sql"] = sql;
        errJson["message"] = "ExecuteFileSQLTextResult failed";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, err );
    }

    results.SetAsText( result->GetAsText(), results.GetLocale() );
    return MapError( sessionId, 0 );
}


// ============================================================================
// SQL_AsObjects ( compactJson )
// Converts {columns:[...], data:[[...], ...]} → [{col:val, ...}, ...]
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_AsObjects( short /* funcId */, const fmx::ExprEnv& env,
                                          const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 1 )
        return MapError( sessionId, 960 );

    std::string input = TextToString( parms.AtAsText( 0 ) );

    try
    {
        auto j = nlohmann::json::parse( input );
        const auto& columns = j.at( "columns" );
        const auto& data    = j.at( "data" );

        nlohmann::json result = nlohmann::json::array();
        for ( const auto& row : data )
        {
            nlohmann::json obj;
            for ( size_t c = 0; c < columns.size() && c < row.size(); ++c )
                obj[ columns[c].get<std::string>() ] = row[c];
            result.push_back( obj );
        }

        SetTextResult( result.dump(), results );
    }
    catch ( ... )
    {
        nlohmann::json err;
        err["error"] = "Invalid input: expected {columns, data} JSON";
        SetErrorResult( err.dump(), results );
        return MapError( sessionId, 1552 );
    }

    return MapError( sessionId, 0 );
}
