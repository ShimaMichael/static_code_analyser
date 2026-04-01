#ifndef CACHEMANAGER_HPP
#define CACHEMANAGER_HPP

/**
 * In-memory cache for tokens, ASTs, and violations keyed by file path.
 */

#include <map>
#include <vector>
#include <memory>
#include <mutex>
#include "../Tokens/Token.hpp"
#include "../AST/ASTNode.hpp"
#include "../violation/Violation.hpp"
#include "../source/SourceFile.hpp"

/**
 * Thread-safe cache component used during one analyzer process run.
 */
class CacheManager {
private:
    std::map<std::string, std::vector<std::shared_ptr<Token>>> tokenCache;
    std::map<std::string, std::shared_ptr<ASTNode>> astCache;
    std::map<std::string, std::vector<std::shared_ptr<Violation>>> violationCache;
    mutable std::mutex cacheMutex;
    bool cacheEnabled;
    int maxCacheSize;

public:
    /**
     * Construct cache manager.
     * @param enabled Enable caching.
     * @param maxSizeMB Max configured size in MB.
     */
    CacheManager(bool enabled = true, int maxSizeMB = 100);

    /**
     * Destroy cache manager.
     */
    ~CacheManager();

    /**
     * Get cached tokens for a file.
     * @param filePath File path key.
     * @return Token list or empty list.
     */
    std::vector<std::shared_ptr<Token>> getTokens(const std::string& filePath);

    /**
     * Store tokens for a file.
     * @param filePath File path key.
     * @param tokens Token list.
     */
    void storeTokens(const std::string& filePath,
                     const std::vector<std::shared_ptr<Token>>& tokens);

    /**
     * Check whether tokens are cached for a file.
     * @param filePath File path key.
     * @return True if present.
     */
    bool hasTokens(const std::string& filePath) const;

    /**
     * Get cached AST for a file.
     * @param filePath File path key.
     * @return AST root or null.
     */
    std::shared_ptr<ASTNode> getAST(const std::string& filePath);

    /**
     * Store AST for a file.
     * @param filePath File path key.
     * @param ast AST root node.
     */
    void storeAST(const std::string& filePath, std::shared_ptr<ASTNode> ast);

    /**
     * Check whether AST is cached for a file.
     * @param filePath File path key.
     * @return True if present.
     */
    bool hasAST(const std::string& filePath) const;

    /**
     * Get cached violations for a file.
     * @param filePath File path key.
     * @return Violation list or empty list.
     */
    std::vector<std::shared_ptr<Violation>> getViolations(const std::string& filePath);

    /**
     * Store violations for a file.
     * @param filePath File path key.
     * @param violations Violation list.
     */
    void storeViolations(const std::string& filePath,
                         const std::vector<std::shared_ptr<Violation>>& violations);

    /**
     * Check whether violations are cached for a file.
     * @param filePath File path key.
     * @return True if present.
     */
    bool hasViolations(const std::string& filePath) const;

    /**
     * Invalidate cache entries for one file.
     * @param filePath File path key.
     */
    void invalidate(const std::string& filePath);

    /**
     * Clear all cached entries.
     */
    void invalidateAll();

    /**
     * Enable or disable cache.
     * @param enabled Cache mode value.
     */
    void setCacheEnabled(bool enabled);

    /**
     * Check cache enabled mode.
     * @return True when enabled.
     */
    bool isCacheEnabled() const;

    /**
     * Get cached item count across stores.
     * @return Combined cache entry count.
     */
    int getCacheSize() const;

    /**
     * Print cache statistics.
     */
    void printCacheStats() const;
};

#endif
