#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

#include <sstream>

// ============================================================================
// CSV Parser (minimal)
// ============================================================================

static std::vector<std::vector<std::string>> ParseCSV( const std::string& data )
{
    std::vector<std::vector<std::string>> rows;
    std::istringstream stream( data );
    std::string line;

    while ( std::getline( stream, line ) )
    {
        if ( line.empty() ) continue;

        // Remove trailing \r if present
        if ( !line.empty() && line.back() == '\r' )
            line.pop_back();

        std::vector<std::string> row;
        std::string field;
        bool inQuote = false;

        for ( size_t i = 0; i < line.size(); ++i )
        {
            char c = line[i];
            if ( inQuote )
            {
                if ( c == '"' && i + 1 < line.size() && line[i + 1] == '"' )
                {
                    field += '"';
                    ++i;
                }
                else if ( c == '"' )
                {
                    inQuote = false;
                }
                else
                {
                    field += c;
                }
            }
            else
            {
                if ( c == '"' )
                    inQuote = true;
                else if ( c == ',' )
                {
                    row.push_back( field );
                    field.clear();
                }
                else
                {
                    field += c;
                }
            }
        }
        row.push_back( field );
        rows.push_back( row );
    }
    return rows;
}

// ============================================================================
// SQL_Import ( data ; tableName ; format ; { optionsJson } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_Import( short /* funcId */, const fmx::ExprEnv& env,
                                        const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 3 )
        return MapError( sessionId, 960 );

    std::string data = TextToString( parms.AtAsText( 0 ) );
    std::string tableName = TextToString( parms.AtAsText( 1 ) );
    std::string format = TextToString( parms.AtAsText( 2 ) );

    std::string dbName;
    // Parse options if provided
    if ( parms.Size() > 3 )
    {
        std::string optionsStr = TextToString( parms.AtAsText( 3 ) );
        try
        {
            auto opts = nlohmann::json::parse( optionsStr );
            if ( opts.contains( "databaseName" ) )
                dbName = opts["databaseName"].get<std::string>();
        }
        catch ( ... ) {}
    }

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    int inserted = 0, failed = 0;
    nlohmann::json errors = nlohmann::json::array();

    // Convert format to lowercase
    for ( auto& c : format ) c = static_cast<char>( tolower( static_cast<unsigned char>( c ) ) );

    if ( format == "csv" )
    {
        auto csvRows = ParseCSV( data );
        if ( csvRows.size() < 2 )
        {
            nlohmann::json errJson;
            errJson["error"] = -1;
            errJson["message"] = "CSV must have at least a header row and one data row";
            SetErrorResult( errJson.dump(), results );
            return MapError( sessionId, -1 );
        }

        // First row is headers (column names)
        const auto& headers = csvRows[0];

        // Build INSERT statement
        std::string insertSQL = "INSERT INTO \"" + tableName + "\" (";
        std::string placeholders;
        for ( size_t i = 0; i < headers.size(); ++i )
        {
            if ( i > 0 ) { insertSQL += ", "; placeholders += ", "; }
            insertSQL += "\"" + headers[i] + "\"";
            placeholders += "?";
        }
        insertSQL += ") VALUES (" + placeholders + ")";

        fmx::TextUniquePtr expression;
        StringToText( insertSQL, *expression );

        // Execute for each data row
        for ( size_t r = 1; r < csvRows.size(); ++r )
        {
            const auto& row = csvRows[r];

            fmx::DataVectUniquePtr sqlParams;
            for ( size_t c = 0; c < headers.size(); ++c )
            {
                fmx::DataUniquePtr param;
                if ( c < row.size() )
                {
                    fmx::TextUniquePtr valText;
                    StringToText( row[c], *valText );
                    param->SetAsText( *valText, param->GetLocale() );
                }
                sqlParams->PushBack( *param );
            }

            fmx::DataUniquePtr result;
            fmx::errcode err = env.ExecuteFileSQLTextResult(
                *expression, *filename, *sqlParams, *result,
                static_cast<fmx::uint16>( '\t' ),
                static_cast<fmx::uint16>( 0x0D )
            );

            if ( err == 0 )
                ++inserted;
            else
            {
                ++failed;
                nlohmann::json e;
                e["row"] = r;
                e["error"] = err;
                errors.push_back( e );
            }
        }
    }
    else if ( format == "json" )
    {
        nlohmann::json jsonData;
        try
        {
            jsonData = nlohmann::json::parse( data );
        }
        catch ( const nlohmann::json::exception& e )
        {
            nlohmann::json errJson;
            errJson["error"] = -1;
            errJson["message"] = std::string( "Invalid JSON: " ) + e.what();
            SetErrorResult( errJson.dump(), results );
            return MapError( sessionId, -1 );
        }

        if ( !jsonData.is_array() )
        {
            nlohmann::json errJson;
            errJson["error"] = -1;
            errJson["message"] = "Expected JSON array of objects";
            SetErrorResult( errJson.dump(), results );
            return MapError( sessionId, -1 );
        }

        for ( size_t r = 0; r < jsonData.size(); ++r )
        {
            const auto& obj = jsonData[r];
            if ( !obj.is_object() ) continue;

            std::string insertSQL = "INSERT INTO \"" + tableName + "\" (";
            std::string placeholders;
            std::vector<std::string> values;
            bool first = true;

            for ( auto it = obj.begin(); it != obj.end(); ++it )
            {
                if ( !first ) { insertSQL += ", "; placeholders += ", "; }
                insertSQL += "\"" + it.key() + "\"";
                placeholders += "?";
                values.push_back( it.value().is_string() ? it.value().get<std::string>()
                                                          : it.value().dump() );
                first = false;
            }
            insertSQL += ") VALUES (" + placeholders + ")";

            fmx::TextUniquePtr expression;
            StringToText( insertSQL, *expression );

            fmx::DataVectUniquePtr sqlParams;
            for ( const auto& v : values )
            {
                fmx::DataUniquePtr param;
                fmx::TextUniquePtr valText;
                StringToText( v, *valText );
                param->SetAsText( *valText, param->GetLocale() );
                sqlParams->PushBack( *param );
            }

            fmx::DataUniquePtr result;
            fmx::errcode err = env.ExecuteFileSQLTextResult(
                *expression, *filename, *sqlParams, *result,
                static_cast<fmx::uint16>( '\t' ),
                static_cast<fmx::uint16>( 0x0D )
            );

            if ( err == 0 )
                ++inserted;
            else
            {
                ++failed;
                nlohmann::json e;
                e["row"] = r;
                e["error"] = err;
                errors.push_back( e );
            }
        }
    }
    else if ( format == "ndjson" )
    {
        std::istringstream stream( data );
        std::string line;
        int rowIdx = 0;

        while ( std::getline( stream, line ) )
        {
            if ( line.empty() ) continue;
            if ( !line.empty() && line.back() == '\r' )
                line.pop_back();

            nlohmann::json obj;
            try
            {
                obj = nlohmann::json::parse( line );
            }
            catch ( ... )
            {
                ++failed;
                nlohmann::json e;
                e["row"] = rowIdx;
                e["error"] = "Invalid JSON line";
                errors.push_back( e );
                ++rowIdx;
                continue;
            }

            if ( !obj.is_object() ) { ++rowIdx; continue; }

            std::string insertSQL = "INSERT INTO \"" + tableName + "\" (";
            std::string placeholders;
            std::vector<std::string> values;
            bool first = true;

            for ( auto it = obj.begin(); it != obj.end(); ++it )
            {
                if ( !first ) { insertSQL += ", "; placeholders += ", "; }
                insertSQL += "\"" + it.key() + "\"";
                placeholders += "?";
                values.push_back( it.value().is_string() ? it.value().get<std::string>()
                                                          : it.value().dump() );
                first = false;
            }
            insertSQL += ") VALUES (" + placeholders + ")";

            fmx::TextUniquePtr expression;
            StringToText( insertSQL, *expression );

            fmx::DataVectUniquePtr sqlParams;
            for ( const auto& v : values )
            {
                fmx::DataUniquePtr param;
                fmx::TextUniquePtr valText;
                StringToText( v, *valText );
                param->SetAsText( *valText, param->GetLocale() );
                sqlParams->PushBack( *param );
            }

            fmx::DataUniquePtr result;
            fmx::errcode err = env.ExecuteFileSQLTextResult(
                *expression, *filename, *sqlParams, *result,
                static_cast<fmx::uint16>( '\t' ),
                static_cast<fmx::uint16>( 0x0D )
            );

            if ( err == 0 )
                ++inserted;
            else
            {
                ++failed;
                nlohmann::json e;
                e["row"] = rowIdx;
                e["error"] = err;
                errors.push_back( e );
            }
            ++rowIdx;
        }
    }
    else
    {
        nlohmann::json errJson;
        errJson["error"] = -1;
        errJson["message"] = "Unsupported format: " + format + ". Use csv, json, or ndjson.";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, -1 );
    }

    nlohmann::json response;
    response["inserted"] = inserted;
    response["failed"] = failed;
    response["errors"] = errors;
    SetTextResult( response.dump(), results );
    return MapError( sessionId, ( failed > 0 ) ? fmx::ExprEnv::kPluginErrResult1 : 0 );
}
