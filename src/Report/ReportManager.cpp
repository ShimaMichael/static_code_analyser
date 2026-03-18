#include "ReportManager.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <iomanip>
#include <algorithm>

namespace fs = std::filesystem;

ReportManager::ReportManager(ReportFormat format, const std::string& destPath)
    : outputFormat(format), destinationPath(destPath) {
    
    // Create destination directory if it doesn't exist
    if (!fs::exists(destinationPath)) {
        fs::create_directories(destinationPath);
    }
}

ReportManager::~ReportManager() {}

void ReportManager::setOutputFormat(ReportFormat format) {
    outputFormat = format;
}

void ReportManager::setDestinationPath(const std::string& path) {
    destinationPath = path;
    if (!fs::exists(destinationPath)) {
        fs::create_directories(destinationPath);
    }
}

ReportFormat ReportManager::getOutputFormat() const {
    return outputFormat;
}

std::string ReportManager::getDestinationPath() const {
    return destinationPath;
}

void ReportManager::generateReport(const std::shared_ptr<AnalysisReport>& report) {
    if (!report) return;

    std::lock_guard<std::mutex> lock(reportMutex);

    std::string fileName = report->getReportId() + getFormatExtension();
    writeReportToFile(report, fileName);
}

void ReportManager::writeReportToFile(const std::shared_ptr<AnalysisReport>& report,
                                      const std::string& fileName) {
    if (!report) return;

    std::string filePath = destinationPath + fileName;
    std::ofstream file(filePath);

    if (!file.is_open()) {
        std::cerr << "Cannot open file for writing: " << filePath << std::endl;
        return;
    }

    std::string formattedReport;
    switch (outputFormat) {
        case ReportFormat::JSON:
            formattedReport = formatReportAsJSON(report);
            break;
        case ReportFormat::CSV:
            formattedReport = formatReportAsCSV(report);
            break;
        case ReportFormat::TXT:
            formattedReport = formatReportAsTXT(report);
            break;
        case ReportFormat::XML:
            formattedReport = formatReportAsXML(report);
            break;
        case ReportFormat::HTML:
            formattedReport = formatReportAsHTML(report);
            break;
        default:
            formattedReport = formatReportAsTXT(report);
    }

    file << formattedReport;
    file.close();

    std::cout << "Report written to: " << filePath << std::endl;
}

std::string ReportManager::formatReportAsJSON(const std::shared_ptr<AnalysisReport>& report) const {
    std::ostringstream oss;
    oss << "{\n";
    oss << "  \"reportId\": \"" << report->getReportId() << "\",\n";
    oss << "  \"project\": \"" << report->getProject()->getName() << "\",\n";
    oss << "  \"generatedAt\": \"" << report->getGeneratedAt() << "\",\n";
    oss << "  \"violations\": [\n";

    const auto& violations = report->getViolations();
    for (size_t i = 0; i < violations.size(); ++i) {
        const auto& v = violations[i];
        oss << "    {\n";
        oss << "      \"id\": \"" << v->getId() << "\",\n";
        oss << "      \"severity\": \"" << v->getSeverityString() << "\",\n";
        oss << "      \"file\": \"" << v->getFile()->getPath() << "\",\n";
        oss << "      \"line\": " << v->getLine() << ",\n";
        oss << "      \"column\": " << v->getColumn() << ",\n";
        oss << "      \"message\": \"" << v->getMessage() << "\"\n";
        oss << "    }";
        if (i < violations.size() - 1) oss << ",";
        oss << "\n";
    }

    oss << "  ],\n";
    oss << "  \"summary\": {\n";
    const auto& summary = report->getSummary();
    oss << "    \"totalViolations\": " << summary.totalViolations << ",\n";
    oss << "    \"info\": " << summary.infoCount << ",\n";
    oss << "    \"warning\": " << summary.warningCount << ",\n";
    oss << "    \"error\": " << summary.errorCount << ",\n";
    oss << "    \"critical\": " << summary.criticalCount << ",\n";
    oss << "    \"analysisTimeMs\": " << summary.analysisTimeMs << "\n";
    oss << "  }\n";
    oss << "}\n";

    return oss.str();
}

std::string ReportManager::formatReportAsCSV(const std::shared_ptr<AnalysisReport>& report) const {
    std::ostringstream oss;
    oss << "ID,Severity,File,Line,Column,Message\n";

    const auto& violations = report->getViolations();
    for (const auto& v : violations) {
        oss << v->getId() << ","
            << v->getSeverityString() << ","
            << v->getFile()->getPath() << ","
            << v->getLine() << ","
            << v->getColumn() << ","
            << "\"" << v->getMessage() << "\"\n";
    }

    return oss.str();
}

std::string ReportManager::formatReportAsTXT(const std::shared_ptr<AnalysisReport>& report) const {
    std::ostringstream oss;
    oss << report->getSummaryString();
    oss << "\n=== Violations ===\n";

    const auto& violations = report->getViolations();
    for (const auto& v : violations) {
        oss << v->toString() << "\n";
    }

    return oss.str();
}

std::string ReportManager::formatReportAsXML(const std::shared_ptr<AnalysisReport>& report) const {
    std::ostringstream oss;
    oss << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    oss << "<report>\n";
    oss << "  <reportId>" << report->getReportId() << "</reportId>\n";
    oss << "  <project>" << report->getProject()->getName() << "</project>\n";
    oss << "  <generatedAt>" << report->getGeneratedAt() << "</generatedAt>\n";
    oss << "  <violations>\n";

    const auto& violations = report->getViolations();
    for (const auto& v : violations) {
        oss << "    <violation>\n";
        oss << "      <id>" << v->getId() << "</id>\n";
        oss << "      <severity>" << v->getSeverityString() << "</severity>\n";
        oss << "      <file>" << v->getFile()->getPath() << "</file>\n";
        oss << "      <line>" << v->getLine() << "</line>\n";
        oss << "      lumn>" << v->getColumn() << "</column>\n";
        oss << "      <message>" << v->getMessage() << "</message>\n";
        oss << "    </violation>\n";
    }

    oss << "  </violations>\n";
    oss << "</report>\n";

    return oss.str();
}

std::string ReportManager::formatReportAsHTML(const std::shared_ptr<AnalysisReport>& report) const {
    std::ostringstream oss;
    oss << "<!DOCTYPE html>\n";
    oss << "<html>\n";
    oss << "<head>\n";
    oss << "  <title>Analysis Report</title>\n";
    oss << "  <style>\n";
    oss << "    body { font-family: Arial, sans-serif; margin: 20px; }\n";
    oss << "    h1 { color: #333; }\n";
    oss << "    table { border-collapse: collapse; width: 100%; margin-top: 20px; }\n";
    oss << "    th, td { border: 1px solid #ddd; padding: 12px; text-align: left; }\n";
    oss << "    th { background-color: #4CAF50; color: white; }\n";
    oss << "    tr:nth-child(even) { background-color: #f2f2f2; }\n";
    oss << "    .critical { background-color: #ffcccc; }\n";
    oss << "    .error { background-color: #ffe6cc; }\n";
    oss << "    .warning { background-color: #ffffcc; }\n";
    oss << "    .info { background-color: #ccffcc; }\n";
    oss << "    .summary { background-color: #e6f3ff; padding: 15px; border-radius: 5px; margin: 20px 0; }\n";
    oss << "  </style>\n";
    oss << "</head>\n";
    oss << "<body>\n";
    oss << "  <h1>Analysis Report: " << report->getProject()->getName() << "</h1>\n";
    oss << "  <p><strong>Report ID:</strong> " << report->getReportId() << "</p>\n";
    oss << "  <p><strong>Generated:</strong> " << report->getGeneratedAt() << "</p>\n";

    const auto& summary = report->getSummary();
    oss << "  <div class=\"summary\">\n";
    oss << "    <h2>Summary</h2>\n";
    oss << "    <p><strong>Total Violations:</strong> " << summary.totalViolations << "</p>\n";
    oss << "    <p><strong>Critical:</strong> " << summary.criticalCount << " | "
        << "<strong>Error:</strong> " << summary.errorCount << " | "
        << "<strong>Warning:</strong> " << summary.warningCount << " | "
        << "<strong>Info:</strong> " << summary.infoCount << "</p>\n";
    oss << "    <p><strong>Analysis Time:</strong> " << summary.analysisTimeMs << " ms</p>\n";
    oss << "  </div>\n";

    oss << "  <h2>Violations</h2>\n";
    oss << "  <table>\n";
    oss << "    <tr><th>ID</th><th>Severity</th><th>File</th><th>Line</th><th>Column</th><th>Message</th></tr>\n";

    const auto& violations = report->getViolations();
    for (const auto& v : violations) {
        std::string severityClass;
        switch (v->getSeverity()) {
            case SeverityLevel::CRITICAL: severityClass = "critical"; break;
            case SeverityLevel::ERROR:    severityClass = "error"; break;
            case SeverityLevel::WARNING:  severityClass = "warning"; break;
            case SeverityLevel::INFO:     severityClass = "info"; break;
        }

        oss << "    <tr class=\"" << severityClass << "\">\n";
        oss << "      <td>" << v->getId() << "</td>\n";
        oss << "      <td>" << v->getSeverityString() << "</td>\n";
        oss << "      <td>" << v->getFile()->getPath() << "</td>\n";
        oss << "      <td>" << v->getLine() << "</td>\n";
        oss << "      <td>" << v->getColumn() << "</td>\n";
        oss << "      <td>" << v->getMessage() << "</td>\n";
        oss << "    </tr>\n";
    }

    oss << "  </table>\n";
    oss << "</body>\n";
    oss << "</html>\n";

    return oss.str();
}

std::map<std::string, int> ReportManager::summariseByRule(
    const std::vector<std::shared_ptr<Violation>>& violations) const {
    
    std::map<std::string, int> summary;
    for (const auto& v : violations) {
        if (v->getRule()) {
            summary[v->getRule()->getId()]++;
        }
    }
    return summary;
}

std::map<std::string, int> ReportManager::summariseByFile(
    const std::vector<std::shared_ptr<Violation>>& violations) const {
    
    std::map<std::string, int> summary;
    for (const auto& v : violations) {
        if (v->getFile()) {
            summary[v->getFile()->getPath()]++;
        }
    }
    return summary;
}

std::map<std::string, int> ReportManager::summariseBySeverity(
    const std::vector<std::shared_ptr<Violation>>& violations) const {
    
    std::map<std::string, int> summary;
    for (const auto& v : violations) {
        summary[v->getSeverityString()]++;
    }
    return summary;
}

std::string ReportManager::getFormatExtension() const {
    switch (outputFormat) {
        case ReportFormat::JSON:  return ".json";
        case ReportFormat::CSV:   return ".csv";
        case ReportFormat::TXT:   return ".txt";
        case ReportFormat::XML:   return ".xml";
        case ReportFormat::HTML:  return ".html";
        default:                  return ".txt";
    }
}
