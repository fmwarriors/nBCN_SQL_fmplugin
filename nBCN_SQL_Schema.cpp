#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

// ============================================================================
// SQL_Tables ( { databaseName } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Tables( short /* funcId */, const fmx::ExprEnv& env,
                                        const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    std::string dbName;
    if ( parms.Size() > 0 )
        dbName = TextToString( parms.AtAsText( 0 ) );

    fmx::TextUniquePtr expression;
    expression->Assign( "SELECT TableName, TableId, BaseTableName, BaseFileName, ModCount FROM FileMaker_Tables",
                        fmx::Text::kEncoding_UTF8 );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    fmx::DataVectUniquePtr sqlParams;
    fmx::RowVectUniquePtr rows;

    fmx::errcode err = env.ExecuteFileSQL( *expression, *filename, *sqlParams, *rows );

    if ( err != 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = err;
        errJson["message"] = "Failed to query FileMaker_Tables";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, err );
    }

    std::vector<std::string> cols = { "TableName", "TableId", "BaseTableName", "BaseFileName", "ModCount" };
    nlohmann::json jsonResult = RowVectToJSON( *rows, cols );
    SetTextResult( jsonResult.dump(), results );
    return MapError( sessionId, 0 );
}

// ============================================================================
// Field display names (FM 26.0+, API >= 77)
// Appends "display_names" and "sql_name" columns only when at least one field
// has custom display names, so older hosts and unnamed tables keep their output.
// ============================================================================

static void AddFieldDisplayNames( const fmx::ExprEnv& env, const std::string& tableName,
                                  const std::string& dbName, nlohmann::json& result )
{
    if ( tableName.find( '"' ) != std::string::npos || dbName.find( '"' ) != std::string::npos )
        return;

    const std::string fileArg = dbName.empty() ? "Get(FileName)" : "\"" + dbName + "\"";
    std::vector<nlohmann::json> displayNames( result["data"].size(), nullptr );
    std::vector<nlohmann::json> sqlNames( result["data"].size(), nullptr );
    bool found = false;

    for ( size_t r = 0; r < result["data"].size(); ++r )
    {
        const nlohmann::json& row = result["data"][r];
        const std::string fieldName = row[0].is_string() ? row[0].get<std::string>() : "";
        if ( fieldName.empty() || fieldName.find( '"' ) != std::string::npos )
            continue;

        fmx::TextUniquePtr expression;
        StringToText( "FieldDisplayNames ( " + fileArg + " ; \"" + tableName + "::" + fieldName + "\" )", *expression );
        fmx::DataUniquePtr value;
        if ( env.Evaluate( *expression, *value ) != 0 || value->GetNativeType() != fmx::Data::kDTText )
            continue;

        nlohmann::json names = nlohmann::json::parse( TextToString( value->GetAsText() ), nullptr, false );
        if ( !names.is_object() || names.empty() )
            continue;

        auto pick = [&names]( const char* key ) -> nlohmann::json
        {
            auto it = names.find( key );
            return ( it != names.end() && it->is_string() && !it->get<std::string>().empty() ) ? *it : nlohmann::json( nullptr );
        };
        nlohmann::json sqlName = pick( "fm_sql" );
        if ( sqlName.is_null() )
            sqlName = pick( "fm_common" );

        displayNames[r] = names;
        sqlNames[r] = sqlName;
        found = true;
    }

    if ( !found )
        return;

    result["columns"].push_back( "display_names" );
    result["columns"].push_back( "sql_name" );
    for ( size_t r = 0; r < result["data"].size(); ++r )
    {
        result["data"][r].push_back( displayNames[r] );
        result["data"][r].push_back( sqlNames[r] );
    }
}

// ============================================================================
// SQL_Columns ( tableName ; { databaseName } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Columns( short /* funcId */, const fmx::ExprEnv& env,
                                         const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 1 )
        return MapError( sessionId, 960 );

    std::string tableName = TextToString( parms.AtAsText( 0 ) );
    std::string dbName;
    if ( parms.Size() > 1 )
        dbName = TextToString( parms.AtAsText( 1 ) );

    fmx::TextUniquePtr expression;
    expression->Assign( "SELECT FieldName, FieldType, FieldId, FieldClass, FieldReps, ModCount FROM FileMaker_Fields WHERE TableName = ?",
                        fmx::Text::kEncoding_UTF8 );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    // Bind tableName as parameter
    fmx::DataVectUniquePtr sqlParams;
    fmx::DataUniquePtr tableParam;
    fmx::TextUniquePtr tableText;
    StringToText( tableName, *tableText );
    tableParam->SetAsText( *tableText, tableParam->GetLocale() );
    sqlParams->PushBack( *tableParam );

    fmx::RowVectUniquePtr rows;
    fmx::errcode err = env.ExecuteFileSQL( *expression, *filename, *sqlParams, *rows );

    if ( err != 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = err;
        errJson["sql"] = "SELECT ... FROM FileMaker_Fields WHERE TableName = '" + tableName + "'";
        errJson["message"] = "Failed to query FileMaker_Fields";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, err );
    }

    // Also populate field metadata cache for this table
    std::vector<std::string> cols = { "FieldName", "FieldType", "FieldId", "FieldClass", "FieldReps", "ModCount" };

    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        std::string cacheKey = tableName + ":" + dbName;
        std::vector<FieldInfo>& fieldCache = session.fieldMetadataCache[cacheKey];
        fieldCache.clear();

        for ( fmx::uint32 r = 0; r < rows->Size(); ++r )
        {
            const fmx::DataVect& row = rows->At( r );
            FieldInfo fi;
            if ( row.Size() > 0 ) fi.fieldName = TextToString( row.AtAsText( 0 ) );
            if ( row.Size() > 1 ) fi.fieldType = TextToString( row.AtAsText( 1 ) );
            if ( row.Size() > 3 ) fi.fieldClass = TextToString( row.AtAsText( 3 ) );
            if ( row.Size() > 4 ) fi.fieldReps = static_cast<int>( row.AtAsNumber( 4 ).AsLong() );
            fieldCache.push_back( fi );
        }
    }

    nlohmann::json jsonResult = RowVectToJSON( *rows, cols );
    if ( g_api_version >= kFieldDisplayNamesAPIVersion )
        AddFieldDisplayNames( env, tableName, dbName, jsonResult );
    SetTextResult( jsonResult.dump(), results );
    return MapError( sessionId, 0 );
}
