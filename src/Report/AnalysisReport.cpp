#include "AnalysisReport.hpp"
#include "../Rule/Rule.hpp"
#include <algorithm>
#include <sstream>
#include <chrono>
#include <iomanip>

AnalysisReport::AnalysisReport(std::shared_ptr<Project> project, 
                               const std::string& reportId)
    : project(project), reportId(reportId) {
    
    // Generate timestamp
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    generatedAt = oss.str();
}

AnalysisReport::~AnalysisReport() {
    violations.clear();
}

std::shared_ptr<Project> AnalysisReport::getProject() const {
    return project;
}

const std::vector<std::shared_ptr<Violation>>& AnalysisReport::getViolations() const {
    return violations;
}

const ReportSummary& AnalysisReport::getSummary() const {
    return summary;
}

std::string AnalysisReport::getReportId() const {
    return reportId;
}

std::string AnalysisReport::getGeneratedAt() const {
    return generatedAt;
}

void AnalysisReport::addViolation(std::shared_ptr<Violation> violation) {
    if (violation) {
        violations.push_back(violation);
    }
}

int AnalysisReport::getViolationCount() const {
    return violations.size();
}

std::vector<std::shared_ptr<Violation>> AnalysisReport::getViolationsBySeverity(
    SeverityLevel severity) const {
    std::vector<std::shared_ptr<Violation>> result;
    for (const auto& v : violations) {
        if (v->getSeverity() == severity) {
            result.push_back(v);
        }
    }
    return result;
}

std::vector<std::shared_ptr<Violation>> AnalysisReport::getViolationsByFile(
    const std::string& filePath) const {
    std::vector<std::shared_ptr<Violation>> result;
    for (const auto& v : violations) {
        if (v->getFile() && v->getFile()->getPath() == filePath) {
            result.push_back(v);
        }
    }
    return result;
}

void AnalysisReport::generateSummary(long analysisTimeMs) {
    summary = ReportSummary{};
    summary.totalViolations = violations.size();
    summary.analysisTimeMs = analysisTimeMs;

    if (project) {
        for (const auto& file : project->getSourceFiles()) {
            if (!file) {
                continue;
            }

            try {
                if (!file->isContentLoaded()) {
                    file->loadContent();
                }

                const std::string content = file->getContent();
                if (!content.empty()) {
                    summary.totalLinesAnalyzed +=
                        static_cast<long long>(std::count(content.begin(), content.end(), '\n')) + 1;
                }
            } catch (...) {
                // Skip unreadable files in summary line count.
            }
        }
    }

    // Count by severity
    for (const auto& v : violations) {
        switch (v->getSeverity()) {
            case SeverityLevel::INFO:     summary.infoCount++; break;
            case SeverityLevel::WARNING:  summary.warningCount++; break;
            case SeverityLevel::ERROR:    summary.errorCount++; break;
            case SeverityLevel::CRITICAL: summary.criticalCount++; break;
        }

        // Count by rule
        if (v->getRule()) {
            summary.violationsByRule[v->getRule()->getId()]++;
        }

        // Count by file
        if (v->getFile()) {
            summary.violationsByFile[v->getFile()->getPath()]++;
        }
    }
}

std::string AnalysisReport::getSummaryString() const {
    std::ostringstream oss;
    oss << "=== Analysis Report Summary ===\n"
        << "Report ID: " << reportId << "\n"
        << "Generated: " << generatedAt << "\n"
        << "Project: " << project->getName() << "\n"
        << "Total Lines Analyzed: " << summary.totalLinesAnalyzed << "\n"
        << "Total Violations: " << summary.totalViolations << "\n"
        << "  - Info: " << summary.infoCount << "\n"
        << "  - Warning: " << summary.warningCount << "\n"
        << "  - Error: " << summary.errorCount << "\n"
        << "  - Critical: " << summary.criticalCount << "\n"
        << "Analysis Time: " << summary.analysisTimeMs << "ms\n";
    return oss.str();
}

std::string AnalysisReport::toString() const {
    std::ostringstream oss;
    oss << "AnalysisReport(" << reportId << ", violations=" 
        << violations.size() << ")";
    return oss.str();
}
