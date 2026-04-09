#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

#include <algorithm>

// ============================================================================
// SQL_QueryContainer ( sql ; format ; { databaseName ; params... } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_QueryContainer( short /* funcId */, const fmx::ExprEnv& env,
                                                const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    if ( parms.Size() < 2 )
        return MapError( sessionId, 960 );

    std::string sql = NormalizeSQL( TextToString( parms.AtAsText( 0 ) ) );
    std::string format = TextToString( parms.AtAsText( 1 ) );

    std::string dbName;
    fmx::uint32 paramStart = 2;
    if ( parms.Size() > 2 )
    {
        dbName = TextToString( parms.AtAsText( 2 ) );
        paramStart = 3;
    }

    // Uppercase the format for SQL GetAs
    std::string fmtUpper = format;
    for ( auto& c : fmtUpper )
        c = static_cast<char>( toupper( static_cast<unsigned char>( c ) ) );

    // Wrap the SQL with GetAs if format is specified and not DEFAULT
    // The caller's SQL should select a container column, e.g.:
    //   "SELECT ContainerField FROM MyTable WHERE ROWID = ?"
    // We wrap it: "SELECT GetAs(ContainerField, 'JPEG') FROM MyTable WHERE ROWID = ?"
    // For simplicity, we assume the SQL is already formed correctly with GetAs
    // or we append FETCH FIRST 1 ROW ONLY if not present.

    // Auto-append FETCH FIRST 1 ROW ONLY if not present
    std::string sqlUpper = sql;
    for ( auto& c : sqlUpper )
        c = static_cast<char>( toupper( static_cast<unsigned char>( c ) ) );

    if ( sqlUpper.find( "FETCH FIRST" ) == std::string::npos &&
         sqlUpper.find( "FETCH NEXT" ) == std::string::npos )
    {
        sql += " FETCH FIRST 1 ROW ONLY";
    }

    fmx::TextUniquePtr expression;
    StringToText( sql, *expression );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    fmx::DataVectUniquePtr sqlParams;
    BuildSQLParams( parms, paramStart, *sqlParams );

    // Use ExecuteFileSQL (RowVect path) to get typed binary data
    fmx::RowVectUniquePtr rows;
    fmx::errcode err = env.ExecuteFileSQL( *expression, *filename, *sqlParams, *rows );

    if ( err != 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = err;
        errJson["sql"] = sql;
        errJson["message"] = "Container query failed";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, err );
    }

    if ( rows->Size() == 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = 0;
        errJson["sql"] = sql;
        errJson["message"] = "No rows returned";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, fmx::ExprEnv::kPluginErrResult1 );
    }

    const fmx::DataVect& row = rows->At( 0 );
    if ( row.Size() == 0 )
    {
        nlohmann::json errJson;
        errJson["error"] = 0;
        errJson["sql"] = sql;
        errJson["message"] = "No columns in result row";
        SetErrorResult( errJson.dump(), results );
        return MapError( sessionId, fmx::ExprEnv::kPluginErrResult1 );
    }

    const fmx::Data& cell = row.At( 0 );
    if ( cell.GetNativeType() == fmx::Data::kDTBinary )
    {
        results.SetBinaryData( cell.GetBinaryData() );
    }
    else
    {
        // Not a container -- return as text
        results.SetAsText( cell.GetAsText(), results.GetLocale() );
    }

    return MapError( sessionId, 0 );
}
