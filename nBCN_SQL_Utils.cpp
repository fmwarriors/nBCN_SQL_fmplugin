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
    nlohmann::json arr = nlohmann::json::array();

    for ( fmx::uint32 r = 0; r < rows.Size(); ++r )
    {
        const fmx::DataVect& row = rows.At( r );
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
        arr.push_back( obj );
    }
    return arr;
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
