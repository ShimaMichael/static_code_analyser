#ifndef WORKERTHREAD_HPP
#define WORKERTHREAD_HPP

/**
 * Worker wrapper that analyzes a single source file.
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
 * Encapsulates file analysis dependencies used by a thread-pool task.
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
     * Construct a worker with shared analysis components.
     * @param id Numeric worker identifier.
     * @param tokeniser Shared tokenizer dependency.
     * @param parser Shared parser dependency.
     * @param ruleManager Shared rule manager dependency.
     * @param cacheManager Shared cache manager dependency.
     */
    WorkerThread(int id,
                 std::shared_ptr<Tokeniser> tokeniser,
                 std::shared_ptr<ASTParser> parser,
                 std::shared_ptr<RuleManager> ruleManager,
                 std::shared_ptr<CacheManager> cacheManager);
    /**
     * Destroy the worker.
     */
    ~WorkerThread();

    /**
     * Analyze one source file and return discovered violations.
     * @param sourceFile Input source file.
     * @return Violations found for the file.
     */
    std::vector<std::shared_ptr<Violation>> analyzeFile(
        const std::shared_ptr<SourceFile>& sourceFile);

    /**
     * Get numeric worker identifier.
     * @return Worker id.
     */
    int getThreadId() const;
    /**
     * Get tokenizer dependency.
     * @return Shared tokenizer.
     */
    std::shared_ptr<Tokeniser> getTokeniser() const;
    /**
     * Get parser dependency.
     * @return Shared parser.
     */
    std::shared_ptr<ASTParser> getParser() const;
    /**
     * Get rule manager dependency.
     * @return Shared rule manager.
     */
    std::shared_ptr<RuleManager> getRuleManager() const;
    /**
     * Get cache manager dependency.
     * @return Shared cache manager.
     */
    std::shared_ptr<CacheManager> getCacheManager() const;

    /**
     * Get a human-readable worker description.
     * @return Worker description string.
     */
    std::string toString() const;
};

#endif
