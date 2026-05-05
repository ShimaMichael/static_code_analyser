#include <iostream>
#include <vector>
#include <memory>
#include <chrono>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <iomanip>
#include "ProjectManager/ProjectManager.hpp"
#include "Analyser/StaticAnalyser.hpp"
#include "Rules/BuiltinRules.hpp"


static void printRuleSummaryTable(
    const std::vector<std::shared_ptr<Violation>>& violations)
{
    struct Stat {
        std::string name;
        std::string category;
        int count = 0;
        SeverityLevel maxSev = SeverityLevel::INFO;
    };
    std::unordered_map<std::string, Stat> stats;

    for (const auto& v : violations) {
        const std::string rid = v->getRule()->getId();
        auto& s = stats[rid];
        if (s.name.empty()) {
            s.name     = v->getRule()->getName();
            s.category = v->getRule()->getCategory();
        }
        ++s.count;
        if (static_cast<int>(v->getSeverity()) > static_cast<int>(s.maxSev))
            s.maxSev = v->getSeverity();
    }


    std::vector<std::pair<std::string, Stat>> rows(stats.begin(), stats.end());
    std::sort(rows.begin(), rows.end(),
              [](const auto& a, const auto& b){ return a.second.count > b.second.count; });


    auto sevLabel = [](SeverityLevel s) -> std::string {
        switch (s) {
            case SeverityLevel::INFO:     return "INFO";
            case SeverityLevel::WARNING:  return "WARNING";
            case SeverityLevel::ERROR:    return "ERROR";
            case SeverityLevel::CRITICAL: return "CRITICAL";
            default:                      return "UNKNOWN";
        }
    };

    std::cout << "\n┌──────────────────────────────┬───────┬──────────┬─────────────┐\n";
    std::cout <<   "│ Rule                         │ Count │ Severity │ Category    │\n";
    std::cout <<   "├──────────────────────────────┼───────┼──────────┼─────────────┤\n";
    for (const auto& [id, s] : rows) {
        std::string name = s.name.size() > 28 ? s.name.substr(0, 25) + "..." : s.name;
        std::string cat  = s.category.size() > 11 ? s.category.substr(0, 11) : s.category;
        std::cout << "│ " << std::left  << std::setw(28) << name
                  << " │ " << std::right << std::setw(5)  << s.count
                  << " │ " << std::left  << std::setw(8)  << sevLabel(s.maxSev)
                  << " │ " << std::left  << std::setw(11) << cat
                  << " │\n";
    }
    std::cout << "├──────────────────────────────┼───────┼──────────┼─────────────┤\n";
    std::cout << "│ " << std::left << std::setw(28) << "TOTAL"
              << " │ " << std::right << std::setw(5) << violations.size()
              << " │          │             │\n";
    std::cout << "└──────────────────────────────┴───────┴──────────┴─────────────┘\n";
}





static void printUsage(const char* prog) {
    std::cout
        << "Usage: " << prog << " <source-dir> [options]\n\n"
        << "Options:\n"
        << "  --threads=N      Worker threads (default: 4)\n"
        << "  --single-thread  Run single-threaded\n"
        << "  --verbose        Print every violation inline\n"
        << "  --profile        Print stage timing breakdown\n"
        << "  --max-line=N     Line-length limit (default: 120)\n"
        << "  --no-cache       Disable token/AST/violation caching\n"
        << "\nExamples:\n"
        << "  " << prog << " ./src --threads=8\n"
        << "  " << prog << " ./src --single-thread --verbose\n"
        << "  " << prog << " ./src --max-line=100 --no-cache\n";
}





int main(int argc, char* argv[]) {
    if (argc < 2) { printUsage(argv[0]); return 1; }

    std::string sourceDir     = argv[1];
    bool        multiThreaded = true;
    int         numThreads    = 4;
    bool        verbose       = false;
    bool        profile       = false;
    int         maxLineLen    = 120;
    bool        useCache      = true;

    for (int i = 2; i < argc; ++i) {
        std::string arg(argv[i]);
        if (arg == "--single-thread") {
            multiThreaded = false; numThreads = 1;
        } else if (arg.find("--threads=") == 0) {
            numThreads = std::max(1, std::stoi(arg.substr(10)));
        } else if (arg == "--verbose") {
            verbose = true;
        } else if (arg == "--profile") {
            profile = true;
        } else if (arg.find("--max-line=") == 0) {
            maxLineLen = std::stoi(arg.substr(11));
        } else if (arg == "--no-cache") {
            useCache = false;
        } else {
            std::cerr << "Unknown option: " << arg << "\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    std::cout << "=== Static Analyser ===\n"
              << "Source dir : " << sourceDir << "\n"
              << "Mode       : " << (multiThreaded ? "multi-threaded" : "single-threaded") << "\n";
    if (multiThreaded)
        std::cout << "Threads    : " << numThreads << "\n";
    std::cout << "Cache      : " << (useCache ? "enabled" : "disabled") << "\n";
    std::cout << "Profile    : " << (profile ? "enabled" : "disabled") << "\n";
    std::cout << "\n";

    try {
        ProjectManager projectMgr;
        auto project = projectMgr.createProject("Analysis", "cpp", sourceDir);
        if (!project) {
            std::cerr << "Error: failed to create project\n";
            return 1;
        }

        auto sourceFiles = projectMgr.discoverSourceFiles(
            sourceDir, {"*.cpp", "*.h", "*.hpp", "*.cc", "*.cxx"});
        if (sourceFiles.empty()) {
            std::cerr << "Error: no source files found in " << sourceDir << "\n";
            return 1;
        }
        std::cout << "Found " << sourceFiles.size() << " source file(s)\n";
        for (const auto& sf : sourceFiles) project->addFile(sf);

        auto analyser = std::make_shared<StaticAnalyser>(project, multiThreaded);
        analyser->setThreadCount(numThreads);
        analyser->setCacheEnabled(useCache);
        analyser->setProfilingEnabled(profile);

        registerBuiltinRules(analyser, maxLineLen, std::cout);


        std::cout << "\nRunning analysis...\n";
        auto t0     = std::chrono::high_resolution_clock::now();
        auto report = analyser->runAnalysis();
        auto t1     = std::chrono::high_resolution_clock::now();
        long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();

        const auto& violations = report->getViolations();


        if (verbose && !violations.empty()) {
            std::cout << "\n── Violations ──────────────────────────────────────────────\n";
            for (const auto& v : violations) {

                std::cout << "[" << std::left << std::setw(8) << v->getSeverityString() << "] "
                          << v->getFile()->getPath()
                          << ":" << v->getLine()
                          << ":" << v->getColumn()
                          << "  [" << v->getRule()->getId() << "]  "
                          << v->getMessage() << "\n";
            }
        }


        if (!violations.empty())
            printRuleSummaryTable(violations);


        std::cout << "\n" << report->getSummaryString();
        std::cout << "Analysis time : " << ms << " ms\n";

        if (profile) {
            const auto p = analyser->getProfilingStats();
            auto perFile = [](long long total, int files) -> long long {
                return files > 0 ? (total / files) : 0;
            };

            std::cout << "\n=== Profiling Breakdown ===\n";
            std::cout << "Files attempted : " << p.filesAttempted << "\n";
            std::cout << "Files succeeded : " << p.filesSucceeded << "\n";
            std::cout << "Files failed    : " << p.filesFailed << "\n";
            std::cout << "Violations      : " << p.totalViolations << "\n";
            std::cout << "Total analysis  : " << p.totalAnalysisMs << " ms\n";
            std::cout << "Load files      : " << p.fileLoadMs << " ms (avg "
                      << perFile(p.fileLoadMs, p.filesAttempted) << " ms/file)\n";
            std::cout << "Tokenize        : " << p.tokeniseMs << " ms (avg "
                      << perFile(p.tokeniseMs, p.filesAttempted) << " ms/file)\n";
            std::cout << "Parse AST       : " << p.parseMs << " ms (avg "
                      << perFile(p.parseMs, p.filesAttempted) << " ms/file)\n";
            std::cout << "Run rules       : " << p.ruleEvalMs << " ms (avg "
                      << perFile(p.ruleEvalMs, p.filesAttempted) << " ms/file)\n";
            std::cout << "Note            : stage totals are cumulative across files and can exceed wall-clock time in multi-threaded runs.\n";
        }

        analyser->generateReport(report);
        analyser->printStats();

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    std::cout << "\n=== Done ===\n";
    return 0;
}
