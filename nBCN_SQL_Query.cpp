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
// SQL_QueryPage ( sql ; pageSize ; offset ; { databaseName ; params... } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_QueryPage( short /* funcId */, const fmx::ExprEnv& env,
                                           const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 3 )
        return MapError( sessionId, 960 );

    std::string sql = NormalizeSQL( TextToString( parms.AtAsText( 0 ) ) );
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

    // Create limited RowVect for pagination
    fmx::RowVectUniquePtr limitedRows;
    // Note: We can't directly limit RowVect, so we'll build the compact JSON manually for pagination
    
    // Build compact JSON result with pagination
    nlohmann::json result = nlohmann::json::object();
    
    // Add columns array
    nlohmann::json columns = nlohmann::json::array();
    for ( fmx::uint32 c = 0; c < columnNames.size(); ++c )
    {
        if ( !columnNames[c].empty() )
            columns.push_back( columnNames[c] );
        else
            columns.push_back( "col" + std::to_string( c + 1 ) );
    }
    
    // If no column names provided, use positional names
    if ( columns.empty() && rows->Size() > 0 )
    {
        fmx::uint32 numCols = rows->At( 0 ).Size();
        for ( fmx::uint32 c = 0; c < numCols; ++c )
        {
            columns.push_back( "col" + std::to_string( c + 1 ) );
        }
    }
    
    result["columns"] = columns;
    
    // Add data array with pagination limit
    nlohmann::json data = nlohmann::json::array();
    fmx::uint32 limit = hasMore ? static_cast<fmx::uint32>( pageSize ) : rows->Size();
    
    for ( fmx::uint32 r = 0; r < limit; ++r )
    {
        const fmx::DataVect& row = rows->At( r );
        nlohmann::json rowArray = nlohmann::json::array();
        
        for ( fmx::uint32 c = 0; c < row.Size(); ++c )
        {
            rowArray.push_back( DataToJSON( row.At( c ) ) );
        }
        data.push_back( rowArray );
    }
    
    result["data"] = data;
    result["offset"] = offset;
    result["page_size"] = pageSize;
    result["has_more"] = hasMore;

    SetTextResult( result.dump(), results );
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

    std::string sql = NormalizeSQL( TextToString( parms.AtAsText( 0 ) ) );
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

    std::string sql = NormalizeSQL( TextToString( parms.AtAsText( 0 ) ) );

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
    nlohmann::json queryResult = RowVectToJSON( *rows, columnNames );

    nlohmann::json envelope;
    envelope["columns"] = queryResult["columns"];
    envelope["data"] = queryResult["data"];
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
