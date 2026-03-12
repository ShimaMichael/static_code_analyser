#ifndef ANALYSISREPORT_HPP
#define ANALYSISREPORT_HPP

#include <string>
#include <vector>
#include <memory>
#include <map>
#include "../violation/Violation.hpp"
#include "../ProjectManager/Project.hpp"

class Rule; // Forward declaration

struct ReportSummary {
    int totalViolations;
    int infoCount;
    int warningCount;
    int errorCount;
    int criticalCount;
    long long totalLinesAnalyzed;
    std::map<std::string, int> violationsByRule;
    std::map<std::string, int> violationsByFile;
    long analysisTimeMs;

    ReportSummary()
        : totalViolations(0), infoCount(0), warningCount(0),
          errorCount(0), criticalCount(0), totalLinesAnalyzed(0),
          analysisTimeMs(0) {}
};

class AnalysisReport {
private:
    std::shared_ptr<Project> project;
    std::vector<std::shared_ptr<Violation>> violations;
    ReportSummary summary;
    std::string reportId;
    std::string generatedAt;

public:
    AnalysisReport(std::shared_ptr<Project> project, const std::string& reportId);
    ~AnalysisReport();

    // Getters
    std::shared_ptr<Project> getProject() const;
    const std::vector<std::shared_ptr<Violation>>& getViolations() const;
    const ReportSummary& getSummary() const;
    std::string getReportId() const;
    std::string getGeneratedAt() const;

    // Violation management
    void addViolation(std::shared_ptr<Violation> violation);
    int getViolationCount() const;
    std::vector<std::shared_ptr<Violation>> getViolationsBySeverity(
        SeverityLevel severity) const;
    std::vector<std::shared_ptr<Violation>> getViolationsByFile(
        const std::string& filePath) const;

    // Summary generation
    void generateSummary(long analysisTimeMs);
    std::string getSummaryString() const;

    // Utility
    std::string toString() const;
};

#endif // ANALYSISREPORT_HPP
