#include "StaticAnalyser.hpp"
#include "AnalysisContext.hpp"
#include "../Thread/WorkerThread.hpp"
#include <iostream>
#include <chrono>
#include <sstream>
#include <future>

StaticAnalyser::StaticAnalyser(std::shared_ptr<Project> project, bool useMultiThreading)
    : project(project), multiThreaded(useMultiThreading), numThreads(4),
      profilingEnabled(false) {
    
    // Initialize managers
    ruleManager = std::make_shared<RuleManager>();
    cacheManager = std::make_shared<CacheManager>(true, 100);
    configManager = std::make_shared<ConfigManager>();
    reportManager = std::make_shared<ReportManager>(ReportFormat::JSON, "./reports/");
    
    // Initialize parsing tools
    tokeniser = std::make_shared<Tokeniser>(Language::CPP);
    parser = std::make_shared<ASTParser>();
    
    // Initialize thread pool
    if (multiThreaded) {
        threadPool = std::make_shared<ThreadPool>(numThreads);
    }
}

StaticAnalyser::~StaticAnalyser() {
    if (threadPool) {
        threadPool->shutdown();
    }
}

void StaticAnalyser::setConfigManager(std::shared_ptr<ConfigManager> config) {
    configManager = config;
    if (project) {
        project->setConfig(config);
    }
}

void StaticAnalyser::setThreadCount(int threads) {
    if (threads <= 0) {
        numThreads = std::thread::hardware_concurrency();
    } else {
        numThreads = threads;
    }
    
    if (threadPool) {
        threadPool->shutdown();
        threadPool = std::make_shared<ThreadPool>(numThreads);
    }
}

void StaticAnalyser::enableMultiThreading(bool enabled) {
    multiThreaded = enabled;
    if (enabled && !threadPool) {
        threadPool = std::make_shared<ThreadPool>(numThreads);
    }
}

void StaticAnalyser::setCacheEnabled(bool enabled) {
    if (cacheManager) {
        cacheManager->setCacheEnabled(enabled);
    }
}

void StaticAnalyser::setProfilingEnabled(bool enabled) {
    profilingEnabled = enabled;
    if (enabled) {
        std::lock_guard<std::mutex> lock(profilingMutex);
        profilingStats = ProfilingStats{};
    }
}

bool StaticAnalyser::isProfilingEnabled() const {
    return profilingEnabled;
}

StaticAnalyser::ProfilingStats StaticAnalyser::getProfilingStats() const {
    std::lock_guard<std::mutex> lock(profilingMutex);
    return profilingStats;
}

void StaticAnalyser::registerRule(std::shared_ptr<Rule> rule) {
    if (rule) {
        rules.push_back(rule);
        ruleManager->registerRule(rule);
    }
}

void StaticAnalyser::registerRules(const std::vector<std::shared_ptr<Rule>>& rulesToRegister) {
    for (const auto& rule : rulesToRegister) {
        registerRule(rule);
    }
}

std::vector<std::shared_ptr<Rule>> StaticAnalyser::getRules() const {
    return rules;
}

std::vector<std::shared_ptr<Violation>> StaticAnalyser::analyzeFileSingleThreaded(
    const std::shared_ptr<SourceFile>& file) {
    
    if (!file) return std::vector<std::shared_ptr<Violation>>();
    
    std::vector<std::shared_ptr<Violation>> violations;
    long long loadMs = 0;
    long long tokeniseMs = 0;
    long long parseMs = 0;
    long long ruleMs = 0;
    bool success = false;
    
    try {
        auto t0 = std::chrono::high_resolution_clock::now();
        file->loadContent();
        auto t1 = std::chrono::high_resolution_clock::now();
        loadMs = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();

        // Use per-call parser/tokeniser state so this path is safe to run concurrently.
        Tokeniser localTokeniser(Language::CPP);
        ASTParser localParser;

        // Tokenize
        auto t2 = std::chrono::high_resolution_clock::now();
        auto tokens = localTokeniser.tokenize(file);
        auto t3 = std::chrono::high_resolution_clock::now();
        tokeniseMs = std::chrono::duration_cast<std::chrono::milliseconds>(t3 - t2).count();
        cacheManager->storeTokens(file->getPath(), tokens);
        
        // Parse AST
        auto t4 = std::chrono::high_resolution_clock::now();
        auto ast = localParser.parse(tokens);
        auto t5 = std::chrono::high_resolution_clock::now();
        parseMs = std::chrono::duration_cast<std::chrono::milliseconds>(t5 - t4).count();
        if (ast) {
            cacheManager->storeAST(file->getPath(), ast);
        }
        
        // Apply rules
        auto t6 = std::chrono::high_resolution_clock::now();
        AnalysisContext context(file, ast, tokens);
        violations = ruleManager->applyRules(context);
        auto t7 = std::chrono::high_resolution_clock::now();
        ruleMs = std::chrono::duration_cast<std::chrono::milliseconds>(t7 - t6).count();
        cacheManager->storeViolations(file->getPath(), violations);
        success = true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error analyzing file " << file->getPath() << ": " << e.what() << std::endl;
    }

    if (profilingEnabled) {
        std::lock_guard<std::mutex> lock(profilingMutex);
        profilingStats.filesAttempted++;
        if (success) {
            profilingStats.filesSucceeded++;
            profilingStats.totalViolations += static_cast<int>(violations.size());
        } else {
            profilingStats.filesFailed++;
        }
        profilingStats.fileLoadMs += loadMs;
        profilingStats.tokeniseMs += tokeniseMs;
        profilingStats.parseMs += parseMs;
        profilingStats.ruleEvalMs += ruleMs;
    }
    
    return violations;
}

std::vector<std::shared_ptr<Violation>> StaticAnalyser::analyzeFileMultiThreaded(
    const std::shared_ptr<SourceFile>& file) {
    
    if (!file || !threadPool) {
        return analyzeFileSingleThreaded(file);
    }
    
    auto worker = std::make_shared<WorkerThread>(0, tokeniser, parser, ruleManager, cacheManager);
    
    auto future = threadPool->enqueue([worker, file]() {
        return worker->analyzeFile(file);
    });
    
    return future.get();
}

std::vector<std::shared_ptr<Violation>> StaticAnalyser::analyzeFile(
    const std::shared_ptr<SourceFile>& file) {
    
    if (multiThreaded && threadPool && numThreads > 1) {
        return analyzeFileMultiThreaded(file);
    } else {
        return analyzeFileSingleThreaded(file);
    }
}

std::shared_ptr<AnalysisReport> StaticAnalyser::runAnalysis() {
    return runAnalysis(rules);
}

std::shared_ptr<AnalysisReport> StaticAnalyser::runAnalysis(
    const std::vector<std::shared_ptr<Rule>>& rulesToUse) {
    (void)rulesToUse;
    
    if (!project) {
        std::cerr << "No project set for analysis" << std::endl;
        return nullptr;
    }

    if (profilingEnabled) {
        std::lock_guard<std::mutex> lock(profilingMutex);
        profilingStats = ProfilingStats{};
    }
    
    auto startTime = std::chrono::high_resolution_clock::now();
    
    // Create report
    auto report = std::make_shared<AnalysisReport>(project, "report_" + std::to_string(
        std::chrono::system_clock::now().time_since_epoch().count()));

    // Analyze each file
    if (multiThreaded && threadPool && numThreads > 1) {
        std::vector<std::future<std::vector<std::shared_ptr<Violation>>>> futures;
        futures.reserve(project->getSourceFiles().size());

        for (const auto& sourceFile : project->getSourceFiles()) {
            futures.push_back(threadPool->enqueue([this, sourceFile]() {
                return analyzeFileSingleThreaded(sourceFile);
            }));
        }

        for (auto& future : futures) {
            auto violations = future.get();
            for (const auto& violation : violations) {
                report->addViolation(violation);
            }
        }
    } else {
        for (const auto& sourceFile : project->getSourceFiles()) {
            auto violations = analyzeFile(sourceFile);
            for (const auto& violation : violations) {
                report->addViolation(violation);
            }
        }
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
    if (profilingEnabled) {
        std::lock_guard<std::mutex> lock(profilingMutex);
        profilingStats.totalAnalysisMs = duration.count();
    }
    
    // Generate summary
    report->generateSummary(duration.count());
    
    return report;
}

void StaticAnalyser::generateReport(const std::shared_ptr<AnalysisReport>& report) {
    if (report && reportManager) {
        reportManager->generateReport(report);
    }
}

std::shared_ptr<Project> StaticAnalyser::getProject() const {
    return project;
}

std::shared_ptr<RuleManager> StaticAnalyser::getRuleManager() const {
    return ruleManager;
}

std::shared_ptr<CacheManager> StaticAnalyser::getCacheManager() const {
    return cacheManager;
}

std::shared_ptr<ReportManager> StaticAnalyser::getReportManager() const {
    return reportManager;
}

std::shared_ptr<ThreadPool> StaticAnalyser::getThreadPool() const {
    return threadPool;
}

bool StaticAnalyser::isMultiThreaded() const {
    return multiThreaded;
}

int StaticAnalyser::getThreadCount() const {
    return numThreads;
}

void StaticAnalyser::printStats() const {
    std::cout << "=== StaticAnalyser Stats ===" << std::endl;
    std::cout << "Project: " << (project ? project->getName() : "None") << std::endl;
    std::cout << "Rules registered: " << rules.size() << std::endl;
    std::cout << "Multi-threaded: " << (multiThreaded ? "Yes" : "No") << std::endl;
    if (multiThreaded) {
        std::cout << "Thread count: " << numThreads << std::endl;
        if (threadPool) {
            std::cout << "Queue size: " << threadPool->getQueueSize() << std::endl;
        }
    }
    if (cacheManager) {
        std::cout << "Cache enabled: " << (cacheManager->isCacheEnabled() ? "Yes" : "No") << std::endl;
        std::cout << "Cached items: " << cacheManager->getCacheSize() << std::endl;
    }
}

std::string StaticAnalyser::toString() const {
    std::ostringstream oss;
    oss << "StaticAnalyser(project=" << (project ? project->getName() : "None")
        << ", rules=" << rules.size()
        << ", threads=" << (multiThreaded ? numThreads : 1) << ")";
    return oss.str();
}
