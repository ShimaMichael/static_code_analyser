#ifndef WORKERTHREAD_HPP
#define WORKERTHREAD_HPP

#include <thread>
#include <memory>
#include <string>
#include "../source/SourceFile.hpp"
#include "../AST/ASTNode.hpp"
#include "../violation/Violation.hpp"
#include "../Tokens/Token.hpp"

// Forward declarations
class Tokeniser;
class ASTParser;
class RuleManager;
class CacheManager;

class WorkerThread {
private:
    int threadId;
    std::shared_ptr<Tokeniser> tokeniser;
    std::shared_ptr<ASTParser> parser;
    std::shared_ptr<RuleManager> ruleManager;
    std::shared_ptr<CacheManager> cacheManager;

public:
    WorkerThread(int id,
                 std::shared_ptr<Tokeniser> tokeniser,
                 std::shared_ptr<ASTParser> parser,
                 std::shared_ptr<RuleManager> ruleManager,
                 std::shared_ptr<CacheManager> cacheManager);
    ~WorkerThread();

    // Analysis work
    std::vector<std::shared_ptr<Violation>> analyzeFile(
        const std::shared_ptr<SourceFile>& sourceFile);

    // Getters
    int getThreadId() const;
    std::shared_ptr<Tokeniser> getTokeniser() const;
    std::shared_ptr<ASTParser> getParser() const;
    std::shared_ptr<RuleManager> getRuleManager() const;
    std::shared_ptr<CacheManager> getCacheManager() const;

    // Utility
    std::string toString() const;
};

#endif // WORKERTHREAD_HPP
