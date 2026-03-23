#ifndef WORKERTHREAD_HPP
#define WORKERTHREAD_HPP

/**
 * @file WorkerThread.hpp
 * @brief Worker wrapper that analyzes a single source file.
 */

#include <thread>
#include <memory>
#include <string>
#include "../source/SourceFile.hpp"
#include "../AST/ASTNode.hpp"
#include "../violation/Violation.hpp"
#include "../Tokens/Token.hpp"

class Tokeniser;
class ASTParser;
class RuleManager;
class CacheManager;

/**
 * @class WorkerThread
 * @brief Encapsulates file analysis dependencies used by a thread-pool task.
 */
class WorkerThread {
private:
    int threadId;
    std::shared_ptr<Tokeniser> tokeniser;
    std::shared_ptr<ASTParser> parser;
    std::shared_ptr<RuleManager> ruleManager;
    std::shared_ptr<CacheManager> cacheManager;

public:
    /**
     * @brief Construct a worker with shared analysis components.
     */
    WorkerThread(int id,
                 std::shared_ptr<Tokeniser> tokeniser,
                 std::shared_ptr<ASTParser> parser,
                 std::shared_ptr<RuleManager> ruleManager,
                 std::shared_ptr<CacheManager> cacheManager);
    /**
     * @brief Destroy the worker.
     */
    ~WorkerThread();

    /**
     * @brief Analyze one source file and return discovered violations.
     * @param sourceFile Input source file.
     * @return Violations found for the file.
     */
    std::vector<std::shared_ptr<Violation>> analyzeFile(
        const std::shared_ptr<SourceFile>& sourceFile);

    /** @brief Get numeric worker identifier. */
    int getThreadId() const;
    /** @brief Get tokenizer dependency. */
    std::shared_ptr<Tokeniser> getTokeniser() const;
    /** @brief Get parser dependency. */
    std::shared_ptr<ASTParser> getParser() const;
    /** @brief Get rule manager dependency. */
    std::shared_ptr<RuleManager> getRuleManager() const;
    /** @brief Get cache manager dependency. */
    std::shared_ptr<CacheManager> getCacheManager() const;

    /** @brief Get a human-readable worker description. */
    std::string toString() const;
};

#endif // WORKERTHREAD_HPP
