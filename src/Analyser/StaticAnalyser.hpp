#ifndef STATICANALYSER_HPP
#define STATICANALYSER_HPP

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

class StaticAnalyser {
public:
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

    // Helper methods
    std::vector<std::shared_ptr<Violation>> analyzeFileSingleThreaded(
        const std::shared_ptr<SourceFile>& file);
    std::vector<std::shared_ptr<Violation>> analyzeFileMultiThreaded(
        const std::shared_ptr<SourceFile>& file);

public:
    StaticAnalyser(std::shared_ptr<Project> project, bool useMultiThreading = true);
    ~StaticAnalyser();

    // Configuration
    void setConfigManager(std::shared_ptr<ConfigManager> config);
    void setThreadCount(int numThreads);
    void enableMultiThreading(bool enabled);
    void setCacheEnabled(bool enabled);
    void setProfilingEnabled(bool enabled);
    bool isProfilingEnabled() const;
    ProfilingStats getProfilingStats() const;

    // Rule management
    void registerRule(std::shared_ptr<Rule> rule);
    void registerRules(const std::vector<std::shared_ptr<Rule>>& rulesToRegister);
    std::vector<std::shared_ptr<Rule>> getRules() const;

    // Analysis execution
    std::shared_ptr<AnalysisReport> runAnalysis();
    std::shared_ptr<AnalysisReport> runAnalysis(const std::vector<std::shared_ptr<Rule>>& rulesToUse);

    // File analysis
    std::vector<std::shared_ptr<Violation>> analyzeFile(
        const std::shared_ptr<SourceFile>& file);

    // Report generation
    void generateReport(const std::shared_ptr<AnalysisReport>& report);

    // Getters
    std::shared_ptr<Project> getProject() const;
    std::shared_ptr<RuleManager> getRuleManager() const;
    std::shared_ptr<CacheManager> getCacheManager() const;
    std::shared_ptr<ReportManager> getReportManager() const;
    std::shared_ptr<ThreadPool> getThreadPool() const;
    bool isMultiThreaded() const;
    int getThreadCount() const;

    // Utility
    void printStats() const;
    std::string toString() const;
};

#endif // STATICANALYSER_HPP
