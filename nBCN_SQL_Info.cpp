#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

// ============================================================================
// SQL_Version ()
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Version( short /* funcId */, const fmx::ExprEnv& env,
                                         const fmx::DataVect& /* parms */, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );
    nlohmann::json v;
    v["version"] = kPluginVersion;
    v["build"] = __DATE__;
    v["api_version"] = g_api_version;
    v["min_api"] = 54;  // FM 13 minimum for core SQL
    v["plugin_id"] = kPluginID;

    // Active features based on detected API version
    nlohmann::json features = nlohmann::json::array();
    features.push_back( "json" );
    features.push_back( "params" );
    features.push_back( "ddl" );
    features.push_back( "cache" );
    features.push_back( "batch" );
    features.push_back( "import" );
    features.push_back( "container" );
    features.push_back( "schema" );
    features.push_back( "watch" );

    if ( g_api_version >= 57 )
    {
        features.push_back( "script_step" );
        features.push_back( "error_detail" );
    }
    if ( g_api_version >= 68 )
    {
        features.push_back( "timing" );
        features.push_back( "profiling" );
        features.push_back( "analyze" );
    }
    if ( g_schema_change_available )
    {
        features.push_back( "schema_change_callback" );
    }

    v["features"] = features;

    SetTextResult( v.dump(), results );
    return MapError( sessionId, 0 );
}

// ============================================================================
// SQL_LastError () / SQL_LastDDLError ()
// Shared handler -- does NOT call NoError or MapError
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_LastError( short funcId, const fmx::ExprEnv& env,
                                           const fmx::DataVect& /* parms */, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();

    fmx::errcode value = 0;
    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        value = ( funcId == kFunc_SQL_LastDDLError ) ? session.lastDDLError : session.lastError;
    }

    fmx::FixPtUniquePtr number;
    number->AssignDouble( static_cast<double>( value ) );
    results.SetAsNumber( *number );

    return 0;
}

// ============================================================================
// SQL_LastProfile ()
// Requires FM 19.6+ (API >= 68)
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_LastProfile( short /* funcId */, const fmx::ExprEnv& env,
                                             const fmx::DataVect& /* parms */, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    nlohmann::json profile;
    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        profile["execution_us"] = session.lastProfile.execution_us;
        profile["rows"] = session.lastProfile.rows;
        profile["sql"] = session.lastProfile.sql;
        profile["cached"] = session.lastProfile.cached;
    }

    SetTextResult( profile.dump(), results );
    return MapError( sessionId, 0 );
}

// ============================================================================
// SQL_Analyze ( sql ; { databaseName } )
// Pseudo-EXPLAIN: table metadata, row estimates, index usage hints
// Requires FM 19.6+ (API >= 68)
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Analyze( short /* funcId */, const fmx::ExprEnv& env,
                                         const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 1 )
        return MapError( sessionId, 960 );

    std::string sql = NormalizeSQL( TextToString( parms.AtAsText( 0 ) ) );

    std::string dbName;
    if ( parms.Size() > 1 )
        dbName = TextToString( parms.AtAsText( 1 ) );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    // Analyze: extract table names from SQL (heuristic: word after FROM/JOIN/INTO/UPDATE)
    std::vector<std::string> tables;
    {
        std::string upper = sql;
        for ( auto& c : upper )
            c = static_cast<char>( toupper( static_cast<unsigned char>( c ) ) );

        const char* keywords[] = { "FROM ", "JOIN ", "INTO ", "UPDATE ", "TABLE " };
        for ( const char* kw : keywords )
        {
            size_t pos = 0;
            while ( ( pos = upper.find( kw, pos ) ) != std::string::npos )
            {
                pos += strlen( kw );
                // Skip whitespace
                while ( pos < upper.size() && upper[pos] == ' ' ) ++pos;
                // Read table name (until space, comma, paren, or end)
                size_t start = pos;
                while ( pos < upper.size() && upper[pos] != ' ' &&
                        upper[pos] != ',' && upper[pos] != '(' &&
                        upper[pos] != ')' && upper[pos] != '\t' &&
                        upper[pos] != '\n' )
                    ++pos;

                if ( pos > start )
                {
                    std::string tbl = sql.substr( start, pos - start );
                    // Remove quotes
                    if ( tbl.size() >= 2 && tbl.front() == '"' && tbl.back() == '"' )
                        tbl = tbl.substr( 1, tbl.size() - 2 );
                    // Avoid duplicates
                    bool found = false;
                    for ( const auto& t : tables )
                        if ( t == tbl ) { found = true; break; }
                    if ( !found )
                        tables.push_back( tbl );
                }
            }
        }
    }

    // Get row count estimates for each table
    nlohmann::json rowEstimates = nlohmann::json::object();
    nlohmann::json tableColumns = nlohmann::json::array();

    for ( const auto& tbl : tables )
    {
        // COUNT(*)
        std::string countSQL = "SELECT COUNT(*) FROM \"" + tbl + "\"";
        fmx::TextUniquePtr countExpr;
        StringToText( countSQL, *countExpr );

        fmx::DataVectUniquePtr emptyParams;
        fmx::RowVectUniquePtr countRows;
        fmx::errcode err = env.ExecuteFileSQL( *countExpr, *filename, *emptyParams, *countRows );

        if ( err == 0 && countRows->Size() > 0 && countRows->At( 0 ).Size() > 0 )
        {
            rowEstimates[tbl] = countRows->At( 0 ).AtAsNumber( 0 ).AsLong();
        }
        else
        {
            rowEstimates[tbl] = -1;
        }

        tableColumns.push_back( tbl );
    }

    // Check for ROWID usage (indexed access)
    bool usesRowId = false;
    {
        std::string upper = sql;
        for ( auto& c : upper )
            c = static_cast<char>( toupper( static_cast<unsigned char>( c ) ) );
        usesRowId = ( upper.find( "ROWID" ) != std::string::npos );
    }

    // Build analysis notes
    nlohmann::json notes = nlohmann::json::array();
    {
        std::string upper = sql;
        for ( auto& c : upper )
            c = static_cast<char>( toupper( static_cast<unsigned char>( c ) ) );

        if ( upper.find( "WHERE" ) == std::string::npos &&
             upper.find( "SELECT" ) != std::string::npos )
            notes.push_back( "No WHERE clause -- full table scan expected" );

        if ( upper.find( "SELECT *" ) != std::string::npos )
            notes.push_back( "SELECT * -- consider specifying columns for better performance" );

        if ( usesRowId )
            notes.push_back( "ROWID used -- indexed access (optimal)" );
    }

    // Time the execution
    int64_t startUs = GetMicrosecondTimestamp( env );

    fmx::TextUniquePtr expression;
    StringToText( sql, *expression );

    fmx::DataVectUniquePtr sqlParams;
    fmx::RowVectUniquePtr rows;
    fmx::errcode err = env.ExecuteFileSQL( *expression, *filename, *sqlParams, *rows );

    int64_t endUs = GetMicrosecondTimestamp( env );

    nlohmann::json analysis;
    analysis["tables"] = tableColumns;
    analysis["row_estimates"] = rowEstimates;
    analysis["uses_rowid"] = usesRowId;
    analysis["notes"] = notes;
    analysis["timing_us"] = endUs - startUs;
    if ( err == 0 )
        analysis["result_rows"] = rows->Size();
    else
        analysis["error"] = err;

    SetTextResult( analysis.dump(), results );
    return MapError( sessionId, 0 );
}
