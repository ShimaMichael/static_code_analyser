#ifndef STATICANALYSER_HPP
#define STATICANALYSER_HPP

/**
 * @file StaticAnalyser.hpp
 * @brief Main orchestration class for project-wide static analysis runs.
 */

#include <memory>
#include <vector>
#include <string>
#include <chrono>
#include <mutex>
#include "../ProjectManager/Project.hpp"
#include "../Rule/Rule.hpp"
#include "../Report/AnalysisReport.hpp"
#include "../Rule/RuleManager.hpp"
#include "../cache/CacheManager.hpp"
#include "../config/ConfigManager.hpp"
#include "../Report/ReportManager.hpp"
#include "../Thread/ThreadPool.hpp"
#include "../Tokens/Tokeniser.hpp"
#include "../AST/ASTParser.hpp"

/**
 * @class StaticAnalyser
 * @brief Coordinates parsing, rule execution, caching, threading, and reporting.
 */
class StaticAnalyser {
public:
    /**
     * @brief Aggregated profiling counters across analyzed files.
     */
    struct ProfilingStats {
        long long totalAnalysisMs = 0;
        long long fileLoadMs = 0;
        long long tokeniseMs = 0;
        long long parseMs = 0;
        long long ruleEvalMs = 0;
        int filesAttempted = 0;
        int filesSucceeded = 0;
        int filesFailed = 0;
        int totalViolations = 0;
    };

private:
    std::shared_ptr<Project> project;
    std::vector<std::shared_ptr<Rule>> rules;
    std::shared_ptr<RuleManager> ruleManager;
    std::shared_ptr<CacheManager> cacheManager;
    std::shared_ptr<ConfigManager> configManager;
    std::shared_ptr<ReportManager> reportManager;
    std::shared_ptr<ThreadPool> threadPool;
    std::shared_ptr<Tokeniser> tokeniser;
    std::shared_ptr<ASTParser> parser;

    bool multiThreaded;
    int numThreads;
    bool profilingEnabled;
    mutable std::mutex profilingMutex;
    ProfilingStats profilingStats;

    /** @brief Analyze one file on current thread. */
    std::vector<std::shared_ptr<Violation>> analyzeFileSingleThreaded(
        const std::shared_ptr<SourceFile>& file);
    /** @brief Analyze one file through thread pool workflow. */
    std::vector<std::shared_ptr<Violation>> analyzeFileMultiThreaded(
        const std::shared_ptr<SourceFile>& file);

public:
    /** @brief Construct analyzer bound to a project. */
    StaticAnalyser(std::shared_ptr<Project> project, bool useMultiThreading = true);
    /** @brief Destroy analyzer and release runtime resources. */
    ~StaticAnalyser();

    /** @brief Attach configuration manager and propagate it to project. */
    void setConfigManager(std::shared_ptr<ConfigManager> config);
    /** @brief Set worker thread count. */
    void setThreadCount(int numThreads);
    /** @brief Enable or disable multithreaded mode. */
    void enableMultiThreading(bool enabled);
    /** @brief Enable or disable in-memory cache use. */
    void setCacheEnabled(bool enabled);
    /** @brief Enable or disable stage profiling. */
    void setProfilingEnabled(bool enabled);
    /** @brief Check whether profiling is enabled. */
    bool isProfilingEnabled() const;
    /** @brief Snapshot profiling counters. */
    ProfilingStats getProfilingStats() const;

    /** @brief Register a single rule. */
    void registerRule(std::shared_ptr<Rule> rule);
    /** @brief Register multiple rules. */
    void registerRules(const std::vector<std::shared_ptr<Rule>>& rulesToRegister);
    /** @brief Get registered rules. */
    std::vector<std::shared_ptr<Rule>> getRules() const;

    /** @brief Run analysis with all registered rules. */
    std::shared_ptr<AnalysisReport> runAnalysis();
    /** @brief Run analysis with explicit rule set. */
    std::shared_ptr<AnalysisReport> runAnalysis(const std::vector<std::shared_ptr<Rule>>& rulesToUse);

    /** @brief Analyze one file using current runtime mode. */
    std::vector<std::shared_ptr<Violation>> analyzeFile(
        const std::shared_ptr<SourceFile>& file);

    /** @brief Generate persisted output from a completed report. */
    void generateReport(const std::shared_ptr<AnalysisReport>& report);

    /** @brief Get bound project. */
    std::shared_ptr<Project> getProject() const;
    /** @brief Get rule manager. */
    std::shared_ptr<RuleManager> getRuleManager() const;
    /** @brief Get cache manager. */
    std::shared_ptr<CacheManager> getCacheManager() const;
    /** @brief Get report manager. */
    std::shared_ptr<ReportManager> getReportManager() const;
    /** @brief Get thread pool. */
    std::shared_ptr<ThreadPool> getThreadPool() const;
    /** @brief Check whether multithreaded mode is enabled. */
    bool isMultiThreaded() const;
    /** @brief Get configured thread count. */
    int getThreadCount() const;

    /** @brief Print analyzer runtime stats to stdout. */
    void printStats() const;
    /** @brief Get compact string representation. */
    std::string toString() const;
};

#endif // STATICANALYSER_HPP
