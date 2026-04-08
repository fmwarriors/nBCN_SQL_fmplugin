#ifndef NBCN_SQL_H
#define NBCN_SQL_H

#include "FMWrapper/FMXExtern.h"
#include "FMWrapper/FMXTypes.h"
#include "FMWrapper/FMXText.h"
#include "FMWrapper/FMXData.h"
#include "FMWrapper/FMXFixPt.h"
#include "FMWrapper/FMXCalcEngine.h"
#include "FMWrapper/FMXBinaryData.h"
#include "FMWrapper/FMXDateTime.h"

#include "nlohmann/json.hpp"

#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <queue>
#include <list>
#include <mutex>
#include <ctime>
#include <chrono>

// ============================================================================
// Plugin Identity
// ============================================================================

static const char* kPluginID              = "nBCN";
static const char* kCompanyName           = "ntwk.es";
static const char* kPluginName            = "nBCN_SQL";
static const char* kPluginDescription     = "Modern FileMaker SQL plugin: JSON output, parameterized queries, DDL/DML, caching, reactive queries";
static const char* kPluginVersion         = "1.0.1";
static const char* kPluginOptionsString   = "nBCN1nnYYYn";

// ============================================================================
// Function IDs (must remain stable after deployment)
// ============================================================================

enum FunctionID : short
{
    kFunc_SQL_Query             = 100,
    kFunc_SQL_QueryRaw          = 101,
    kFunc_SQL_QueryPage         = 102,
    kFunc_SQL_QueryCached       = 103,
    kFunc_SQL_QueryTimed        = 104,
    kFunc_SQL_Execute           = 105,
    kFunc_SQL_Batch             = 106,
    kFunc_SQL_Import            = 107,
    kFunc_SQL_DDLStatus         = 108,
    kFunc_SQL_QueryContainer    = 109,
    kFunc_SQL_Tables            = 110,
    kFunc_SQL_Columns           = 111,
    kFunc_SQL_CacheInvalidate   = 112,
    kFunc_SQL_CacheStats        = 113,
    kFunc_SQL_CacheConfig       = 114,
    kFunc_SQL_Watch             = 115,
    kFunc_SQL_Unwatch           = 116,
    kFunc_SQL_WatchList         = 117,
    kFunc_SQL_LastProfile       = 118,
    kFunc_SQL_Analyze           = 119,
    kFunc_SQL_Version           = 120,

    kFunc_SQL_LastError         = 990,
    kFunc_SQL_LastDDLError      = 991,

    kStep_SQL_ExecuteDDL        = 200
};

// ============================================================================
// Per-Session State Types
// ============================================================================

struct DDLCommand
{
    std::string sql;
    std::string databaseName;
    fmx::errcode result = 0;
    bool done = false;
};

struct ProfileData
{
    int64_t execution_us = 0;
    int64_t rows = 0;
    std::string sql;
    bool cached = false;
};

struct FieldInfo
{
    std::string fieldName;
    std::string fieldType;
    std::string fieldClass;
    int fieldReps = 1;
};

struct CacheEntry
{
    std::string key;
    std::string resultJson;
    size_t sizeBytes = 0;
    time_t expiresAt = 0;
};

class LRUCache
{
public:
    LRUCache() = default;

    void setMaxBytes( size_t maxBytes );
    void setDefaultTTL( int seconds );

    bool get( const std::string& key, std::string& outResult );
    void put( const std::string& key, const std::string& resultJson, int ttlSeconds );

    void invalidateByPattern( const std::string& pattern );
    void invalidateByTable( const std::string& tableName );
    void invalidateAll();

    nlohmann::json stats() const;

private:
    void evictExpired();
    void evictIfNeeded( size_t newEntrySize );

    size_t m_maxBytes = 10 * 1024 * 1024;  // 10 MB default
    int m_defaultTTL = 300;                  // 5 minutes default
    size_t m_currentBytes = 0;
    int64_t m_hits = 0;
    int64_t m_misses = 0;

    std::list<CacheEntry> m_entries;
    std::unordered_map<std::string, std::list<CacheEntry>::iterator> m_index;
};

struct WatchEntry
{
    std::string watchId;
    std::string sql;
    std::string scriptName;
    std::string databaseName;
    int intervalSeconds = 30;
    std::string lastResultHash;
    time_t lastCheckTime = 0;
};

struct SessionState
{
    std::queue<DDLCommand> ddlQueue;
    DDLCommand lastDDLResult;
    LRUCache cache;
    std::map<std::string, WatchEntry> watches;
    ProfileData lastProfile;
    std::map<std::string, std::vector<FieldInfo>> fieldMetadataCache;  // key: "tableName:dbName"
    fmx::errcode lastError = 0;
    fmx::errcode lastDDLError = 0;
};

// ============================================================================
// Global State (extern declarations -- defined in nBCN_SQL.cpp)
// ============================================================================

extern FMX_ExternCallPtr gFMX_ExternCallPtr;

extern int g_api_version;
extern FMX_UChar g_app_type;
extern bool g_schema_change_available;

extern std::mutex g_session_mutex;
extern std::map<fmx::ptrtype, SessionState> g_sessions;

// ============================================================================
// Session Helpers
// ============================================================================

SessionState& GetSessionState( fmx::ptrtype sessionId );

// ============================================================================
// Registration (nBCN_SQL_Registration.cpp)
// ============================================================================

void RegisterAllFunctions( fmx::int16 version );
void UnregisterAllFunctions( fmx::int16 version );

// ============================================================================
// Function Handlers -- Forward Declarations
// ============================================================================

// Query (nBCN_SQL_Query.cpp)
FMX_PROC(fmx::errcode) Do_SQL_Query( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_QueryRaw( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_QueryPage( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_QueryCached( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_QueryTimed( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Execute (nBCN_SQL_Execute.cpp)
FMX_PROC(fmx::errcode) Do_SQL_Execute( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_DDLStatus( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Batch (nBCN_SQL_Batch.cpp)
FMX_PROC(fmx::errcode) Do_SQL_Batch( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Import (nBCN_SQL_Import.cpp)
FMX_PROC(fmx::errcode) Do_SQL_Import( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Container (nBCN_SQL_Container.cpp)
FMX_PROC(fmx::errcode) Do_SQL_QueryContainer( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Schema (nBCN_SQL_Schema.cpp)
FMX_PROC(fmx::errcode) Do_SQL_Tables( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_Columns( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Cache (nBCN_SQL_Cache.cpp)
FMX_PROC(fmx::errcode) Do_SQL_CacheInvalidate( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_CacheStats( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_CacheConfig( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Watch (nBCN_SQL_Watch.cpp)
FMX_PROC(fmx::errcode) Do_SQL_Watch( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_Unwatch( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_WatchList( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Info (nBCN_SQL_Info.cpp)
FMX_PROC(fmx::errcode) Do_SQL_LastProfile( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_Analyze( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_Version( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Error Tracking (nBCN_SQL_Info.cpp)
FMX_PROC(fmx::errcode) Do_SQL_LastError( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

#endif // NBCN_SQL_H
