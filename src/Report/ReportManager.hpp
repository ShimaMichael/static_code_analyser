#ifndef REPORTMANAGER_HPP
#define REPORTMANAGER_HPP

#include <string>
#include <vector>
#include <memory>
#include <map>
#include <mutex>
#include "../Report/AnalysisReport.hpp"
#include "../violation/Violation.hpp"

enum class ReportFormat {
    JSON,
    CSV,
    TXT,
    XML,
    HTML
};

class ReportManager {
private:
    ReportFormat outputFormat;
    std::string destinationPath;
    mutable std::mutex reportMutex;

public:
    ReportManager(ReportFormat format = ReportFormat::JSON,
                  const std::string& destPath = "./reports/");
    ~ReportManager();

    // Setters
    void setOutputFormat(ReportFormat format);
    void setDestinationPath(const std::string& path);

    // Getters
    ReportFormat getOutputFormat() const;
    std::string getDestinationPath() const;

    // Report generation
    void generateReport(const std::shared_ptr<AnalysisReport>& report);
    void writeReportToFile(const std::shared_ptr<AnalysisReport>& report,
                           const std::string& fileName);

    // Report formatting
    std::string formatReportAsJSON(const std::shared_ptr<AnalysisReport>& report) const;
    std::string formatReportAsCSV(const std::shared_ptr<AnalysisReport>& report) const;
    std::string formatReportAsTXT(const std::shared_ptr<AnalysisReport>& report) const;
    std::string formatReportAsXML(const std::shared_ptr<AnalysisReport>& report) const;
    std::string formatReportAsHTML(const std::shared_ptr<AnalysisReport>& report) const;

    // Summary operations
    std::map<std::string, int> summariseByRule(
        const std::vector<std::shared_ptr<Violation>>& violations) const;
    std::map<std::string, int> summariseByFile(
        const std::vector<std::shared_ptr<Violation>>& violations) const;
    std::map<std::string, int> summariseBySeverity(
        const std::vector<std::shared_ptr<Violation>>& violations) const;

    // Utility
    std::string getFormatExtension() const;
};

#endif // REPORTMANAGER_HPP
