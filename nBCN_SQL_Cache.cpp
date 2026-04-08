#include "nBCN_SQL.h"
#include "nBCN_SQL_Utils.h"

// ============================================================================
// LRUCache Implementation
// ============================================================================

void LRUCache::setMaxBytes( size_t maxBytes )
{
    m_maxBytes = maxBytes;
    evictIfNeeded( 0 );
}

void LRUCache::setDefaultTTL( int seconds )
{
    m_defaultTTL = seconds;
}

bool LRUCache::get( const std::string& key, std::string& outResult )
{
    evictExpired();

    auto it = m_index.find( key );
    if ( it == m_index.end() )
    {
        ++m_misses;
        return false;
    }

    // Move to front (most recently used)
    m_entries.splice( m_entries.begin(), m_entries, it->second );
    outResult = it->second->resultJson;
    ++m_hits;
    return true;
}

void LRUCache::put( const std::string& key, const std::string& resultJson, int ttlSeconds )
{
    // Remove existing entry if present
    auto it = m_index.find( key );
    if ( it != m_index.end() )
    {
        m_currentBytes -= it->second->sizeBytes;
        m_entries.erase( it->second );
        m_index.erase( it );
    }

    int ttl = ( ttlSeconds > 0 ) ? ttlSeconds : m_defaultTTL;
    size_t entrySize = key.size() + resultJson.size() + sizeof( CacheEntry );

    evictIfNeeded( entrySize );

    CacheEntry entry;
    entry.key = key;
    entry.resultJson = resultJson;
    entry.sizeBytes = entrySize;
    entry.expiresAt = time( nullptr ) + ttl;

    m_entries.push_front( entry );
    m_index[key] = m_entries.begin();
    m_currentBytes += entrySize;
}

void LRUCache::invalidateByPattern( const std::string& pattern )
{
    if ( pattern.empty() )
    {
        invalidateAll();
        return;
    }

    // Simple substring match for pattern
    for ( auto it = m_entries.begin(); it != m_entries.end(); )
    {
        if ( it->key.find( pattern ) != std::string::npos )
        {
            m_currentBytes -= it->sizeBytes;
            m_index.erase( it->key );
            it = m_entries.erase( it );
        }
        else
        {
            ++it;
        }
    }
}

void LRUCache::invalidateByTable( const std::string& tableName )
{
    invalidateByPattern( tableName );
}

void LRUCache::invalidateAll()
{
    m_entries.clear();
    m_index.clear();
    m_currentBytes = 0;
}

nlohmann::json LRUCache::stats() const
{
    nlohmann::json s;
    s["entries"] = m_entries.size();
    s["hits"] = m_hits;
    s["misses"] = m_misses;
    s["size_bytes"] = m_currentBytes;
    s["max_bytes"] = m_maxBytes;
    return s;
}

void LRUCache::evictExpired()
{
    time_t now = time( nullptr );
    for ( auto it = m_entries.begin(); it != m_entries.end(); )
    {
        if ( it->expiresAt <= now )
        {
            m_currentBytes -= it->sizeBytes;
            m_index.erase( it->key );
            it = m_entries.erase( it );
        }
        else
        {
            ++it;
        }
    }
}

void LRUCache::evictIfNeeded( size_t newEntrySize )
{
    evictExpired();

    while ( m_currentBytes + newEntrySize > m_maxBytes && !m_entries.empty() )
    {
        // Evict least recently used (back of list)
        m_currentBytes -= m_entries.back().sizeBytes;
        m_index.erase( m_entries.back().key );
        m_entries.pop_back();
    }
}

// ============================================================================
// SQL_CacheInvalidate ( { pattern } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_CacheInvalidate( short /* funcId */, const fmx::ExprEnv& env,
                                                  const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    std::string pattern;
    if ( parms.Size() > 0 )
        pattern = TextToString( parms.AtAsText( 0 ) );

    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        session.cache.invalidateByPattern( pattern );
    }

    nlohmann::json response;
    response["status"] = "ok";
    response["pattern"] = pattern.empty() ? "*" : pattern;
    SetTextResult( response.dump(), results );
    return MapError( sessionId, 0 );
}

// ============================================================================
// SQL_CacheStats ()
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_CacheStats( short /* funcId */, const fmx::ExprEnv& env,
                                            const fmx::DataVect& /* parms */, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    nlohmann::json statsJson;
    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );
        statsJson = session.cache.stats();
    }

    SetTextResult( statsJson.dump(), results );
    return MapError( sessionId, 0 );
}

// ============================================================================
// SQL_CacheConfig ( { maxBytesPerSession ; defaultTTLSeconds } )
// ============================================================================

FMX_PROC(fmx::errcode) Do_SQL_CacheConfig( short /* funcId */, const fmx::ExprEnv& env,
                                             const fmx::DataVect& parms, fmx::Data& results )
{
    fmx::ptrtype sessionId = env.SessionID();
    NoError( sessionId );

    {
        std::lock_guard<std::mutex> lock( g_session_mutex );
        SessionState& session = GetSessionState( sessionId );

        if ( parms.Size() > 0 )
            session.cache.setMaxBytes( static_cast<size_t>( parms.AtAsNumber( 0 ).AsLong() ) );

        if ( parms.Size() > 1 )
            session.cache.setDefaultTTL( static_cast<int>( parms.AtAsNumber( 1 ).AsLong() ) );
    }

    nlohmann::json response;
    response["status"] = "ok";
    SetTextResult( response.dump(), results );
    return MapError( sessionId, 0 );
}
