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
#include <queue>
#include <mutex>
#include <ctime>

// ============================================================================
// Plugin Identity
// ============================================================================

static const char* kPluginID              = "nBCN";
static const char* kCompanyName           = "nBCN Software";
static const char* kPluginName            = "nBCN SQL advanced";
static const char* kPluginDescription     = "Provides advanced SQL capabilities";
static const char* kPluginVersion         = "1.0.11";
static const char* kPluginOptionsString   = "nBCN1nnYYYn";
static const int   kMinAPIVersion         = 54;  // FileMaker 13 — minimum for core SQL
static const int   kFieldDisplayNamesAPIVersion = 77;  // FileMaker 26.0+ — custom field display names

// ============================================================================
// Function IDs (must remain stable after deployment)
// ============================================================================

enum FunctionID : short
{
    kFunc_SQL_Query             = 100,
    kFunc_SQL_QueryRaw          = 101,
    kFunc_SQL_Execute           = 102,
    kFunc_SQL_Batch             = 103,
    kFunc_SQL_DDLStatus         = 104,
    kFunc_SQL_QueryContainer    = 105,
    kFunc_SQL_Tables            = 106,
    kFunc_SQL_Columns           = 107,
    kFunc_SQL_LastProfile       = 108,
    kFunc_SQL_Analyze           = 109,
    kFunc_SQL_Version           = 110,
    kFunc_SQL_AsObjects         = 111,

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

struct SessionState
{
    std::queue<DDLCommand> ddlQueue;
    DDLCommand lastDDLResult;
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
FMX_PROC(fmx::errcode) Do_SQL_AsObjects( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Execute (nBCN_SQL_Execute.cpp)
FMX_PROC(fmx::errcode) Do_SQL_Execute( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_DDLStatus( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Batch (nBCN_SQL_Batch.cpp)
FMX_PROC(fmx::errcode) Do_SQL_Batch( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Container (nBCN_SQL_Container.cpp)
FMX_PROC(fmx::errcode) Do_SQL_QueryContainer( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Schema (nBCN_SQL_Schema.cpp)
FMX_PROC(fmx::errcode) Do_SQL_Tables( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_Columns( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Info (nBCN_SQL_Info.cpp)
FMX_PROC(fmx::errcode) Do_SQL_LastProfile( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_Analyze( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );
FMX_PROC(fmx::errcode) Do_SQL_Version( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

// Error Tracking (nBCN_SQL_Info.cpp)
FMX_PROC(fmx::errcode) Do_SQL_LastError( short funcId, const fmx::ExprEnv& env, const fmx::DataVect& parms, fmx::Data& results );

#endif // NBCN_SQL_H
