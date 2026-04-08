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

    std::string sql = TextToString( parms.AtAsText( 0 ) );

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

    std::string sql = TextToString( parms.AtAsText( 0 ) );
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
// SQL_QueryPage ( sql ; pageSize ; offset ; { databaseName ; params... } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_QueryPage( short /* funcId */, const fmx::ExprEnv& env,
                                           const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 3 )
        return MapError( sessionId, 960 );

    std::string sql = TextToString( parms.AtAsText( 0 ) );
    int pageSize = static_cast<int>( parms.AtAsNumber( 1 ).AsLong() );
    int offset = static_cast<int>( parms.AtAsNumber( 2 ).AsLong() );

    std::string dbName;
    fmx::uint32 paramStart = 3;
    if ( parms.Size() > 3 )
    {
        dbName = TextToString( parms.AtAsText( 3 ) );
        paramStart = 4;
    }

    // Append OFFSET/FETCH FIRST to SQL
    // Request one extra row to determine has_more
    std::string pagedSQL = sql + " OFFSET " + std::to_string( offset )
                         + " ROWS FETCH FIRST " + std::to_string( pageSize + 1 )
                         + " ROWS ONLY";

    fmx::TextUniquePtr expression;
    StringToText( pagedSQL, *expression );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    fmx::DataVectUniquePtr sqlParams;
    BuildSQLParams( parms, paramStart, *sqlParams );

    fmx::RowVectUniquePtr rows;
    fmx::errcode err = env.ExecuteFileSQL( *expression, *filename, *sqlParams, *rows );

    if ( err != 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = err;
        errJson["sql"] = pagedSQL;
        errJson["message"] = "Paginated query failed";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, err );
    }

    bool hasMore = ( static_cast<int>( rows->Size() ) > pageSize );

    // Resolve column names for the original SQL (before pagination)
    std::vector<std::string> columnNames = GetColumnNamesForQuery( sql, dbName, sessionId, env );

    // Build JSON result, limiting to pageSize rows
    nlohmann::json dataArr = nlohmann::json::array();
    fmx::uint32 limit = hasMore ? static_cast<fmx::uint32>( pageSize ) : rows->Size();
    for ( fmx::uint32 r = 0; r < limit; ++r )
    {
        const fmx::DataVect& row = rows->At( r );
        nlohmann::json obj = nlohmann::json::object();
        for ( fmx::uint32 c = 0; c < row.Size(); ++c )
        {
            std::string key;
            if ( c < columnNames.size() && !columnNames[c].empty() )
                key = columnNames[c];
            else
                key = "col" + std::to_string( c + 1 );

            // Handle duplicate key names by appending _N suffix
            if ( obj.contains( key ) )
            {
                int suffix = 2;
                std::string candidate;
                do {
                    candidate = key + "_" + std::to_string( suffix++ );
                } while ( obj.contains( candidate ) );
                key = candidate;
            }

            obj[key] = DataToJSON( row.At( c ) );
        }
        dataArr.push_back( obj );
    }

    nlohmann::json envelope;
    envelope["data"] = dataArr;
    envelope["offset"] = offset;
    envelope["page_size"] = pageSize;
    envelope["has_more"] = hasMore;

    SetTextResult( envelope.dump(), results );
    return MapError( sessionId, 0 );
}

// ============================================================================
// SQL_QueryCached ( sql ; ttlSeconds ; { databaseName ; params... } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_QueryCached( short /* funcId */, const fmx::ExprEnv& env,
                                             const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 2 )
        return MapError( sessionId, 960 );

    std::string sql = TextToString( parms.AtAsText( 0 ) );
    int ttl = static_cast<int>( parms.AtAsNumber( 1 ).AsLong() );

    std::string dbName;
    fmx::uint32 paramStart = 2;
    if ( parms.Size() > 2 )
    {
        dbName = TextToString( parms.AtAsText( 2 ) );
        paramStart = 3;
    }

    // Build cache key
    std::string cacheKey = HashCacheKey( sql, dbName, parms, paramStart );

    // Check cache
    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        std::string cached;
        if ( session.cache.get( cacheKey, cached ) )
        {
            session.lastProfile.sql = sql;
            session.lastProfile.rows = 0;
            session.lastProfile.cached = true;
            session.lastProfile.execution_us = 0;
            SetTextResult( cached, results );
            return MapError( sessionId, 0 );
        }
    }

    // Cache miss: execute query
    fmx::TextUniquePtr expression;
    StringToText( sql, *expression );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    fmx::DataVectUniquePtr sqlParams;
    BuildSQLParams( parms, paramStart, *sqlParams );

    fmx::RowVectUniquePtr rows;
    fmx::errcode err = env.ExecuteFileSQL( *expression, *filename, *sqlParams, *rows );

    if ( err != 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = err;
        errJson["sql"] = sql;
        errJson["message"] = "Cached query execution failed";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, err );
    }

    // Resolve column names for caching and JSON generation
    std::vector<std::string> columnNames = GetColumnNamesForQuery( sql, dbName, sessionId, env );
    nlohmann::json jsonResult = RowVectToJSON( *rows, columnNames );
    std::string jsonStr = jsonResult.dump();

    // Store in cache
    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        session.cache.put( cacheKey, jsonStr, ttl );
        session.lastProfile.sql = sql;
        session.lastProfile.rows = rows->Size();
        session.lastProfile.cached = false;
        session.lastProfile.execution_us = 0;
    }

    SetTextResult( jsonStr, results );
    return MapError( sessionId, 0 );
}

// ============================================================================
// SQL_QueryTimed ( sql ; { databaseName ; params... } )
// Requires FM 19.6+ (API >= 68)
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_QueryTimed( short /* funcId */, const fmx::ExprEnv& env,
                                            const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 1 )
        return MapError( sessionId, 960 );

    std::string sql = TextToString( parms.AtAsText( 0 ) );

    std::string dbName;
    fmx::uint32 paramStart = 1;
    if ( parms.Size() > 1 )
    {
        dbName = TextToString( parms.AtAsText( 1 ) );
        paramStart = 2;
    }

    fmx::TextUniquePtr expression;
    StringToText( sql, *expression );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    fmx::DataVectUniquePtr sqlParams;
    BuildSQLParams( parms, paramStart, *sqlParams );

    // Time the execution
    int64_t startUs = GetMicrosecondTimestamp( env );

    fmx::RowVectUniquePtr rows;
    fmx::errcode err = env.ExecuteFileSQL( *expression, *filename, *sqlParams, *rows );

    int64_t endUs = GetMicrosecondTimestamp( env );
    int64_t elapsedUs = endUs - startUs;

    if ( err != 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = err;
        errJson["sql"] = sql;
        errJson["execution_us"] = elapsedUs;
        errJson["message"] = "Timed query failed";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, err );
    }

    // Resolve column names for the query
    std::vector<std::string> columnNames = GetColumnNamesForQuery( sql, dbName, sessionId, env );
    nlohmann::json dataArr = RowVectToJSON( *rows, columnNames );

    nlohmann::json envelope;
    envelope["data"] = dataArr;
    envelope["execution_us"] = elapsedUs;
    envelope["rows"] = rows->Size();

    // Store profile
    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        session.lastProfile.sql = sql;
        session.lastProfile.rows = rows->Size();
        session.lastProfile.execution_us = elapsedUs;
        session.lastProfile.cached = false;
    }

    SetTextResult( envelope.dump(), results );
    return MapError( sessionId, 0 );
}
