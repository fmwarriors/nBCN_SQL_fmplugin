#include "nBCN_SQL_Utils.h"

#include <algorithm>
#include <cctype>
#include <functional>
#include <sstream>

// ============================================================================
// Text Conversion
// ============================================================================

std::string TextToString( const fmx::Text& fmText )
{
    fmx::uint32 textSize = fmText.GetSize();
    if ( textSize == 0 )
        return std::string();

    // Allocate buffer for UTF-8 (worst case: 4 bytes per character + null)
    std::vector<char> buffer( textSize * 4 + 1, 0 );
    fmx::uint32 bytesWritten = fmText.GetBytesEx(
        buffer.data(),
        static_cast<fmx::uint32>( buffer.size() ),
        0,
        textSize,
        fmx::Text::kEncoding_UTF8
    );
    return std::string( buffer.data(), bytesWritten );
}

void StringToText( const std::string& str, fmx::Text& fmText )
{
    fmText.Assign( str.c_str(), fmx::Text::kEncoding_UTF8 );
}

void CopyToBuffer( const char* src, fmx::unichar16* dest )
{
    while ( *src )
    {
        *dest++ = static_cast<fmx::unichar16>( *src++ );
    }
    *dest = 0;
}

// ============================================================================
// Result Helpers
// ============================================================================

void SetTextResult( const std::string& str, fmx::Data& results )
{
    fmx::TextUniquePtr text;
    text->Assign( str.c_str(), fmx::Text::kEncoding_UTF8 );
    fmx::LocaleUniquePtr locale;
    results.SetAsText( *text, *locale );
}

fmx::errcode SetErrorResult( const std::string& jsonDetail, fmx::Data& results )
{
    SetTextResult( jsonDetail, results );
    return fmx::ExprEnv::kPluginErrResult1;
}

// ============================================================================
// Error Tracking Helpers
// ============================================================================

void NoError( fmx::ptrtype sessionId )
{
    std::lock_guard<std::mutex> lock( g_session_mutex );
    SessionState& session = GetSessionState( sessionId );
    session.lastError = 0;
    session.lastDDLError = 0;
}

fmx::errcode MapError( fmx::ptrtype sessionId, fmx::errcode error )
{
    std::lock_guard<std::mutex> lock( g_session_mutex );
    SessionState& session = GetSessionState( sessionId );
    session.lastError = error;
    return error;
}

fmx::errcode MapDDLError( fmx::ptrtype sessionId, fmx::errcode error )
{
    std::lock_guard<std::mutex> lock( g_session_mutex );
    SessionState& session = GetSessionState( sessionId );
    session.lastError = error;
    session.lastDDLError = error;
    return error;
}

// ============================================================================
// SQL Parameter Builder
// ============================================================================

void BuildSQLParams( const fmx::DataVect& parms, fmx::uint32 startIndex,
                     fmx::DataVect& sqlParams )
{
    for ( fmx::uint32 i = startIndex; i < parms.Size(); ++i )
    {
        const fmx::Data& src = parms.At( i );
        fmx::DataUniquePtr param;

        switch ( src.GetNativeType() )
        {
            case fmx::Data::kDTText:
                param->SetAsText( src.GetAsText(), src.GetLocale() );
                break;
            case fmx::Data::kDTNumber:
                param->SetAsNumber( src.GetAsNumber() );
                break;
            case fmx::Data::kDTDate:
                param->SetAsDate( src.GetAsDate() );
                break;
            case fmx::Data::kDTTime:
                param->SetAsTime( src.GetAsTime() );
                break;
            case fmx::Data::kDTTimeStamp:
                param->SetAsTimeStamp( src.GetAsTimeStamp() );
                break;
            case fmx::Data::kDTBinary:
                param->SetBinaryData( src.GetBinaryData() );
                break;
            default:
                param->SetAsText( src.GetAsText(), src.GetLocale() );
                break;
        }
        sqlParams.PushBack( *param );
    }
}

// ============================================================================
// DDL Detection
// ============================================================================

static std::string TrimLeft( const std::string& str )
{
    size_t start = str.find_first_not_of( " \t\n\r" );
    return ( start == std::string::npos ) ? "" : str.substr( start );
}

static bool StartsWithCI( const std::string& str, const char* prefix )
{
    size_t len = strlen( prefix );
    if ( str.size() < len )
        return false;
    for ( size_t i = 0; i < len; ++i )
    {
        if ( toupper( static_cast<unsigned char>( str[i] ) ) !=
             toupper( static_cast<unsigned char>( prefix[i] ) ) )
            return false;
    }
    return true;
}

bool IsDDLCommand( const std::string& sql )
{
    std::string trimmed = TrimLeft( sql );
    return StartsWithCI( trimmed, "ALTER" ) ||
           StartsWithCI( trimmed, "CREATE" ) ||
           StartsWithCI( trimmed, "DROP" ) ||
           StartsWithCI( trimmed, "TRUNCATE" );
}

// ============================================================================
// JSON Serialization
// ============================================================================

nlohmann::json DataToJSON( const fmx::Data& data )
{
    if ( data.IsEmpty() )
        return nullptr;  // SQL NULL -> JSON null

    switch ( data.GetNativeType() )
    {
        case fmx::Data::kDTText:
        {
            std::string val = TextToString( data.GetAsText() );
            return val;
        }
        case fmx::Data::kDTNumber:
        {
            const fmx::FixPt& num = data.GetAsNumber();
            // Check if integer
            double d = num.AsFloat();
            int64_t i = static_cast<int64_t>( d );
            if ( static_cast<double>( i ) == d )
                return i;
            return d;
        }
        case fmx::Data::kDTDate:
        {
            const fmx::DateTime& dt = data.GetAsDate();
            char buf[32];
            snprintf( buf, sizeof(buf), "%04d-%02d-%02d",
                      dt.GetYear(), dt.GetMonth(), dt.GetDay() );
            return std::string( buf );
        }
        case fmx::Data::kDTTime:
        {
            const fmx::DateTime& dt = data.GetAsTime();
            char buf[32];
            snprintf( buf, sizeof(buf), "%02d:%02d:%02d",
                      static_cast<int>( dt.GetHour() ),
                      dt.GetMinute(), dt.GetSec() );
            return std::string( buf );
        }
        case fmx::Data::kDTTimeStamp:
        {
            const fmx::DateTime& dt = data.GetAsTimeStamp();
            char buf[64];
            snprintf( buf, sizeof(buf), "%04d-%02d-%02dT%02d:%02d:%02d",
                      dt.GetYear(), dt.GetMonth(), dt.GetDay(),
                      static_cast<int>( dt.GetHour() ),
                      dt.GetMinute(), dt.GetSec() );
            return std::string( buf );
        }
        case fmx::Data::kDTBinary:
        {
            // Container: return metadata placeholder
            const fmx::BinaryData& bd = data.GetBinaryData();
            nlohmann::json obj;
            obj["_type"] = "container";
            obj["_size"] = bd.GetTotalSize();
            obj["_fetch"] = "use SQL_QueryContainer";
            return obj;
        }
        case fmx::Data::kDTBoolean:
            return data.GetAsBoolean();

        default:
            return nullptr;
    }
}

nlohmann::json RowVectToJSON( const fmx::RowVect& rows,
                              const std::vector<std::string>& columnNames )
{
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
    if ( columns.empty() && rows.Size() > 0 )
    {
        fmx::uint32 numCols = rows.At( 0 ).Size();
        for ( fmx::uint32 c = 0; c < numCols; ++c )
        {
            columns.push_back( "col" + std::to_string( c + 1 ) );
        }
    }
    
    result["columns"] = columns;
    
    // Add data array
    nlohmann::json data = nlohmann::json::array();
    
    for ( fmx::uint32 r = 0; r < rows.Size(); ++r )
    {
        const fmx::DataVect& row = rows.At( r );
        nlohmann::json rowArray = nlohmann::json::array();
        
        for ( fmx::uint32 c = 0; c < row.Size(); ++c )
        {
            rowArray.push_back( DataToJSON( row.At( c ) ) );
        }
        data.push_back( rowArray );
    }
    
    result["data"] = data;
    return result;
}

// ============================================================================
// Hashing (simple FNV-1a for cache keys)
// ============================================================================

static uint64_t FNV1aHash( const std::string& input )
{
    uint64_t hash = 14695981039346656037ULL;
    for ( char c : input )
    {
        hash ^= static_cast<uint64_t>( static_cast<unsigned char>( c ) );
        hash *= 1099511628211ULL;
    }
    return hash;
}

std::string HashCacheKey( const std::string& sql, const std::string& db,
                          const fmx::DataVect& parms, fmx::uint32 startIndex )
{
    std::string combined = sql + "\x00" + db;
    for ( fmx::uint32 i = startIndex; i < parms.Size(); ++i )
    {
        combined += "\x00";
        combined += TextToString( parms.At( i ).GetAsText() );
    }
    uint64_t hash = FNV1aHash( combined );

    char buf[20];
    snprintf( buf, sizeof(buf), "%016llx", static_cast<unsigned long long>( hash ) );
    return std::string( buf );
}

// ============================================================================
// SQL Normalization
// ============================================================================

std::string NormalizeSQL( const std::string& sql )
{
    std::string pass1;
    pass1.reserve( sql.size() );

    size_t i = 0;
    while ( i < sql.size() )
    {
        // Block comment /* ... */
        if ( i + 1 < sql.size() && sql[i] == '/' && sql[i + 1] == '*' )
        {
            i += 2;
            while ( i + 1 < sql.size() && !( sql[i] == '*' && sql[i + 1] == '/' ) )
                ++i;
            if ( i + 1 < sql.size() )
                i += 2;
            pass1 += ' ';
            continue;
        }

        // Line comment --
        if ( i + 1 < sql.size() && sql[i] == '-' && sql[i + 1] == '-' )
        {
            while ( i < sql.size() && sql[i] != '\n' && sql[i] != '\r' )
                ++i;
            pass1 += ' ';
            continue;
        }

        // FileMaker ¶ (U+00B6, UTF-8: 0xC2 0xB6)
        if ( i + 1 < sql.size() &&
             static_cast<unsigned char>( sql[i] )     == 0xC2 &&
             static_cast<unsigned char>( sql[i + 1] ) == 0xB6 )
        {
            pass1 += ' ';
            i += 2;
            continue;
        }

        // CR, LF, TAB → space
        if ( sql[i] == '\r' || sql[i] == '\n' || sql[i] == '\t' )
        {
            pass1 += ' ';
            ++i;
            continue;
        }

        pass1 += sql[i];
        ++i;
    }

    // Collapse runs of spaces and trim
    std::string result;
    result.reserve( pass1.size() );
    bool prevSpace = true;  // true trims leading spaces
    for ( char c : pass1 )
    {
        if ( c == ' ' )
        {
            if ( !prevSpace )
                result += ' ';
            prevSpace = true;
        }
        else
        {
            result += c;
            prevSpace = false;
        }
    }

    // Trim trailing space
    if ( !result.empty() && result.back() == ' ' )
        result.pop_back();

    return result;
}

// ============================================================================
// Column Name Resolution
// ============================================================================

static std::string ToLower( const std::string& str )
{
    std::string result;
    result.reserve( str.size() );
    for ( char c : str )
        result += std::tolower( static_cast<unsigned char>( c ) );
    return result;
}

// Find the start position of `keyword` in `haystack` (already lowercased),
// requiring that it is surrounded by whitespace or string boundaries.
// Returns std::string::npos if not found.
static size_t FindKeyword( const std::string& haystack, const std::string& keyword,
                           size_t startFrom = 0 )
{
    size_t pos = startFrom;
    while ( true )
    {
        pos = haystack.find( keyword, pos );
        if ( pos == std::string::npos )
            return std::string::npos;

        bool prevOk = ( pos == 0 || std::isspace( static_cast<unsigned char>( haystack[pos - 1] ) ) );
        bool nextOk = ( pos + keyword.size() >= haystack.size() ||
                        std::isspace( static_cast<unsigned char>( haystack[pos + keyword.size()] ) ) );
        if ( prevOk && nextOk )
            return pos;
        ++pos;
    }
}

std::vector<std::string> ExtractTableNamesFromSQL( const std::string& sql )
{
    std::vector<std::string> tables;

    // Lowercase but preserve spaces so positions match the original sql
    std::string lowerSql = ToLower( sql );

    // Find FROM clause using word-boundary search (handles tabs/newlines too)
    size_t fromPos = FindKeyword( lowerSql, "from" );

    if ( fromPos == std::string::npos )
        return tables;  // No FROM clause found

    // Start after "FROM" — positions now align with original sql
    size_t tableStart = fromPos + 4;
    
    // Skip whitespace after FROM
    while ( tableStart < sql.length() && std::isspace( static_cast<unsigned char>( sql[tableStart] ) ) )
        tableStart++;
    
    // Find end of table name by looking for common SQL keywords
    size_t tableEnd = sql.length();
    std::vector<std::string> stopWords = {"where", "group", "order", "limit", "offset", "join", "inner", "left", "right", "cross", "having", "union", "intersect", "except"};
    
    for ( const auto& word : stopWords )
    {
        size_t pos = FindKeyword( lowerSql, word, tableStart );
        if ( pos != std::string::npos && pos < tableEnd )
            tableEnd = pos;
    }
    
    // Also stop at first whitespace if we haven't found a stop word
    if ( tableEnd == sql.length() )
    {
        size_t spacePos = sql.find( ' ', tableStart );
        if ( spacePos != std::string::npos )
            tableEnd = spacePos;
    }
    
    // Extract table name
    std::string tableName = sql.substr( tableStart, tableEnd - tableStart );
    
    // Trim whitespace and remove quotes
    size_t first = tableName.find_first_not_of( " \t\n\r\"`[]" );
    size_t last = tableName.find_last_not_of( " \t\n\r\"`[]" );
    
    if ( first != std::string::npos && last != std::string::npos )
    {
        tableName = tableName.substr( first, last - first + 1 );
        if ( !tableName.empty() )
            tables.push_back( tableName );
    }
    
    return tables;
}

std::vector<std::string> GetColumnNamesForQuery( const std::string& sql, const std::string& dbName,
                                                  fmx::ptrtype sessionId, const fmx::ExprEnv& env )
{
    std::vector<std::string> columnNames;

    // --- Step 1: parse the SELECT column list (case-insensitive) ---
    // Positions are safe because ToLower preserves string length.
    std::string lowerSql = ToLower( sql );
    size_t selectPos = FindKeyword( lowerSql, "select" );
    size_t fromPos   = FindKeyword( lowerSql, "from" );

    bool isWildcard = false;

    if ( selectPos != std::string::npos && fromPos != std::string::npos && fromPos > selectPos )
    {
        // Extract the raw SELECT clause from the original (non-lowercased) sql
        // so field names keep their original casing.
        // Skip past "SELECT" (6 chars) and any following whitespace.
        size_t clauseStart = selectPos + 6;
        while ( clauseStart < sql.size() && std::isspace( static_cast<unsigned char>( sql[clauseStart] ) ) )
            ++clauseStart;
        std::string selectClause = sql.substr( clauseStart, fromPos - clauseStart );
        // Returns true if s is a plain identifier: word chars + optional quotes/brackets only
        auto isPlainIdentifier = []( const std::string& s ) -> bool {
            for ( char c : s )
            {
                if ( !std::isalnum( static_cast<unsigned char>( c ) ) && c != '_' &&
                     c != '"' && c != '`' && c != '[' && c != ']' )
                    return false;
            }
            return !s.empty();
        };

        fmx::uint32 colIndex = 0;
        std::stringstream ss( selectClause );
        std::string token;
        while ( std::getline( ss, token, ',' ) )
        {
            size_t first = token.find_first_not_of( " \t\n\r" );
            size_t last  = token.find_last_not_of( " \t\n\r" );
            if ( first == std::string::npos ) { ++colIndex; continue; }
            std::string col = token.substr( first, last - first + 1 );

            // Resolve AS alias first (e.g. "COUNT(*) AS total" → "total")
            size_t asPos = FindKeyword( ToLower( col ), "as" );
            if ( asPos != std::string::npos )
            {
                size_t aliasStart = asPos + 2;
                while ( aliasStart < col.size() && std::isspace( static_cast<unsigned char>( col[aliasStart] ) ) )
                    ++aliasStart;
                col = col.substr( aliasStart );
                size_t aliasEnd = col.find_last_not_of( " \t\n\r" );
                if ( aliasEnd != std::string::npos )
                    col = col.substr( 0, aliasEnd + 1 );
            }
            else
            {
                // Strip table prefix (e.g. "contact.first_name" → "first_name")
                size_t dotPos = col.find( '.' );
                if ( dotPos != std::string::npos )
                    col = col.substr( dotPos + 1 );

                // If what remains is an expression (function call, operator, etc.)
                // use a positional fallback — the caller will fill in col{n}
                if ( !isPlainIdentifier( col ) )
                    col = "";
            }

            if ( col == "*" )
            {
                isWildcard = true;
                break;
            }
            columnNames.push_back( col );
            ++colIndex;
        }
    }

    // Explicit column list: return immediately — no need for FileMaker_Fields.
    if ( !isWildcard && !columnNames.empty() )
        return columnNames;

    // --- Step 2: SELECT * — resolve ordered field list via FileMaker_Fields ---
    columnNames.clear();

    std::vector<std::string> tables = ExtractTableNamesFromSQL( sql );
    if ( tables.size() != 1 )
        return columnNames;  // multi-table or unparseable — caller falls back to col1/col2

    std::string tableName = tables[0];
    std::string cacheKey  = tableName + ":" + dbName;

    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        auto it = session.fieldMetadataCache.find( cacheKey );
        if ( it != session.fieldMetadataCache.end() )
        {
            for ( const auto& field : it->second )
                columnNames.push_back( field.fieldName );
            return columnNames;
        }
    }

    // Cache miss: query FileMaker_Fields
    fmx::TextUniquePtr expression;
    expression->Assign( "SELECT FieldName FROM FileMaker_Fields WHERE TableName = ? ORDER BY FieldId",
                        fmx::Text::kEncoding_UTF8 );

    fmx::TextUniquePtr filename;
    if ( !dbName.empty() )
        StringToText( dbName, *filename );

    fmx::DataVectUniquePtr sqlParams;
    fmx::DataUniquePtr    tableParam;
    fmx::TextUniquePtr    tableText;
    StringToText( tableName, *tableText );
    tableParam->SetAsText( *tableText, tableParam->GetLocale() );
    sqlParams->PushBack( *tableParam );

    fmx::RowVectUniquePtr rows;
    fmx::errcode err = env.ExecuteFileSQL( *expression, *filename, *sqlParams, *rows );

    if ( err == 0 )
    {
        std::vector<FieldInfo> fieldCache;
        for ( fmx::uint32 r = 0; r < rows->Size(); ++r )
        {
            const fmx::DataVect& row = rows->At( r );
            if ( row.Size() > 0 )
            {
                std::string fieldName = TextToString( row.AtAsText( 0 ) );
                columnNames.push_back( fieldName );
                FieldInfo fi;
                fi.fieldName  = fieldName;
                fi.fieldType  = "";
                fi.fieldClass = "";
                fi.fieldReps  = 1;
                fieldCache.push_back( fi );
            }
        }
        {
            std::lock_guard<std::mutex> lock( g_session_mutex );
            SessionState& session = GetSessionState( sessionId );
            session.fieldMetadataCache[cacheKey] = fieldCache;
        }
    }

    return columnNames;
}

// ============================================================================
// Timing
// ============================================================================

int64_t GetMicrosecondTimestamp( const fmx::ExprEnv& env )
{
    if ( g_api_version < 68 )  // FM 19.6+
        return 0;

    fmx::DataUniquePtr result;
    fmx::errcode err = env.EvaluateGetFunction(
        fmx::ExprEnv::kGet_CurrentTimeUTCMicroseconds, *result );

    if ( err == 0 )
    {
        const fmx::FixPt& num = result->GetAsNumber();
        return num.AsLong64();
    }
    return 0;
}
