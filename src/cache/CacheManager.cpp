#include "CacheManager.hpp"
#include <iostream>

CacheManager::CacheManager(bool enabled, int maxSizeMB)
    : cacheEnabled(enabled), maxCacheSize(maxSizeMB) {}

CacheManager::~CacheManager() {
    invalidateAll();
}

std::vector<std::shared_ptr<Token>> CacheManager::getTokens(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(cacheMutex);
    auto it = tokenCache.find(filePath);
    if (it != tokenCache.end()) {
        return it->second;
    }
    return std::vector<std::shared_ptr<Token>>();
}

void CacheManager::storeTokens(const std::string& filePath,
                               const std::vector<std::shared_ptr<Token>>& tokens) {
    if (!cacheEnabled) return;
    
    std::lock_guard<std::mutex> lock(cacheMutex);
    tokenCache[filePath] = tokens;
}

bool CacheManager::hasTokens(const std::string& filePath) const {
    std::lock_guard<std::mutex> lock(cacheMutex);
    return tokenCache.find(filePath) != tokenCache.end();
}

std::shared_ptr<ASTNode> CacheManager::getAST(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(cacheMutex);
    auto it = astCache.find(filePath);
    if (it != astCache.end()) {
        return it->second;
    }
    return nullptr;
}

void CacheManager::storeAST(const std::string& filePath, std::shared_ptr<ASTNode> ast) {
    if (!cacheEnabled || !ast) return;
    
    std::lock_guard<std::mutex> lock(cacheMutex);
    astCache[filePath] = ast;
}

bool CacheManager::hasAST(const std::string& filePath) const {
    std::lock_guard<std::mutex> lock(cacheMutex);
    return astCache.find(filePath) != astCache.end();
}

std::vector<std::shared_ptr<Violation>> CacheManager::getViolations(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(cacheMutex);
    auto it = violationCache.find(filePath);
    if (it != violationCache.end()) {
        return it->second;
    }
    return std::vector<std::shared_ptr<Violation>>();
}

void CacheManager::storeViolations(const std::string& filePath,
                                   const std::vector<std::shared_ptr<Violation>>& violations) {
    if (!cacheEnabled) return;
    
    std::lock_guard<std::mutex> lock(cacheMutex);
    violationCache[filePath] = violations;
}

bool CacheManager::hasViolations(const std::string& filePath) const {
    std::lock_guard<std::mutex> lock(cacheMutex);
    return violationCache.find(filePath) != violationCache.end();
}

void CacheManager::invalidate(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(cacheMutex);
    tokenCache.erase(filePath);
    astCache.erase(filePath);
    violationCache.erase(filePath);
}

void CacheManager::invalidateAll() {
    std::lock_guard<std::mutex> lock(cacheMutex);
    tokenCache.clear();
    astCache.clear();
    violationCache.clear();
}

void CacheManager::setCacheEnabled(bool enabled) {
    cacheEnabled = enabled;
    if (!enabled) {
        invalidateAll();
    }
}

bool CacheManager::isCacheEnabled() const {
    return cacheEnabled;
}

int CacheManager::getCacheSize() const {
    std::lock_guard<std::mutex> lock(cacheMutex);
    return tokenCache.size() + astCache.size() + violationCache.size();
}

void CacheManager::printCacheStats() const {
    std::lock_guard<std::mutex> lock(cacheMutex);
    std::cout << "=== Cache Statistics ===" << std::endl;
    std::cout << "Tokens cached: " << tokenCache.size() << std::endl;
    std::cout << "ASTs cached: " << astCache.size() << std::endl;
    std::cout << "Violations cached: " << violationCache.size() << std::endl;
    std::cout << "Cache enabled: " << (cacheEnabled ? "Yes" : "No") << std::endl;
}
