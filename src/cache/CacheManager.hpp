#ifndef CACHEMANAGER_HPP
#define CACHEMANAGER_HPP

#include <map>
#include <vector>
#include <memory>
#include <mutex>
#include "../Tokens/Token.hpp"
#include "../AST/ASTNode.hpp"
#include "../violation/Violation.hpp"
#include "../source/SourceFile.hpp"

class CacheManager {
private:
    // Caches: keyed by file path
    std::map<std::string, std::vector<std::shared_ptr<Token>>> tokenCache;
    std::map<std::string, std::shared_ptr<ASTNode>> astCache;
    std::map<std::string, std::vector<std::shared_ptr<Violation>>> violationCache;
    
    // Thread-safety
    mutable std::mutex cacheMutex;

    // Configuration
    bool cacheEnabled;
    int maxCacheSize; // In MB

public:
    CacheManager(bool enabled = true, int maxSizeMB = 100);
    ~CacheManager();

    // Token cache operations
    std::vector<std::shared_ptr<Token>> getTokens(const std::string& filePath);
    void storeTokens(const std::string& filePath,
                     const std::vector<std::shared_ptr<Token>>& tokens);
    bool hasTokens(const std::string& filePath) const;

    // AST cache operations
    std::shared_ptr<ASTNode> getAST(const std::string& filePath);
    void storeAST(const std::string& filePath, std::shared_ptr<ASTNode> ast);
    bool hasAST(const std::string& filePath) const;

    // Violation cache operations
    std::vector<std::shared_ptr<Violation>> getViolations(const std::string& filePath);
    void storeViolations(const std::string& filePath,
                         const std::vector<std::shared_ptr<Violation>>& violations);
    bool hasViolations(const std::string& filePath) const;

    // Cache management
    void invalidate(const std::string& filePath);
    void invalidateAll();
    void setCacheEnabled(bool enabled);
    bool isCacheEnabled() const;

    // Statistics
    int getCacheSize() const;
    void printCacheStats() const;
};

#endif // CACHEMANAGER_HPP
