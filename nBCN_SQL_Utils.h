#ifndef NBCN_SQL_UTILS_H
#define NBCN_SQL_UTILS_H

#include "nBCN_SQL.h"

// ============================================================================
// Text Conversion
// ============================================================================

std::string TextToString( const fmx::Text& fmText );
void StringToText( const std::string& str, fmx::Text& fmText );
void CopyToBuffer( const char* src, fmx::unichar16* dest );

// ============================================================================
// Result Helpers
// ============================================================================

void SetTextResult( const std::string& str, fmx::Data& results );
fmx::errcode SetErrorResult( const std::string& jsonDetail, fmx::Data& results );

// ============================================================================
// Error Tracking Helpers
// ============================================================================

// Clear both lastError and lastDDLError for the session. Call at the start of
// every plugin function except the error-getter itself.
void NoError( fmx::ptrtype sessionId );

// Persist error in session's lastError and return the errcode to FileMaker.
// Call as the return value of every plugin function.
fmx::errcode MapError( fmx::ptrtype sessionId, fmx::errcode error );

// Persist error in session's lastError AND lastDDLError (for DDL commands).
fmx::errcode MapDDLError( fmx::ptrtype sessionId, fmx::errcode error );

// ============================================================================
// SQL Parameter Builder
// ============================================================================

// Build a DataVect of SQL bind parameters from the function's DataVect,
// starting at startIndex. Preserves native types (text, number, date, etc.).
void BuildSQLParams( const fmx::DataVect& parms, fmx::uint32 startIndex,
                     fmx::DataVect& sqlParams );

// ============================================================================
// DDL Detection
// ============================================================================

bool IsDDLCommand( const std::string& sql );

// ============================================================================
// JSON Serialization
// ============================================================================

// Convert a single fmx::Data value to a nlohmann::json value based on native type.
nlohmann::json DataToJSON( const fmx::Data& data );

// Convert a full RowVect result set to a JSON array of objects.
// columnNames: if provided, used as JSON keys; otherwise positional keys (col1, col2, ...).
nlohmann::json RowVectToJSON( const fmx::RowVect& rows,
                              const std::vector<std::string>& columnNames = {} );

// ============================================================================
// Hashing (for cache keys)
// ============================================================================

std::string HashCacheKey( const std::string& sql, const std::string& db,
                          const fmx::DataVect& parms, fmx::uint32 startIndex );

// ============================================================================
// SQL Normalization
// ============================================================================

// Strip block comments (/* ... */), line comments (--), FileMaker ¶,
// CR/LF/TAB → space, collapse runs of spaces, trim.
std::string NormalizeSQL( const std::string& sql );

// ============================================================================
// Column Name Resolution
// ============================================================================

// Extract table names from a SELECT statement (simple parser for single-table queries)
std::vector<std::string> ExtractTableNamesFromSQL( const std::string& sql );

// Get column names for a query by resolving field metadata from FileMaker_Fields
std::vector<std::string> GetColumnNamesForQuery( const std::string& sql, const std::string& dbName,
                                                  fmx::ptrtype sessionId, const fmx::ExprEnv& env );

// ============================================================================
// Timing (FM 19.6+, API >= 68)
// ============================================================================

int64_t GetMicrosecondTimestamp( const fmx::ExprEnv& env );

#endif // NBCN_SQL_UTILS_H
