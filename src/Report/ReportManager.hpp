#ifndef REPORTMANAGER_HPP
#define REPORTMANAGER_HPP

/**
 * Report formatting and persistence manager.
 */

#include <string>
#include <vector>
#include <memory>
#include <map>
#include <mutex>
#include "../Report/AnalysisReport.hpp"
#include "../violation/Violation.hpp"

/**
 * Output formats supported by report manager.
 */
enum class ReportFormat {
    JSON,
    CSV,
    TXT,
    XML,
    HTML
};

/**
 * Converts reports to output formats and writes them to destination.
 */
class ReportManager {
private:
    ReportFormat outputFormat;
    std::string destinationPath;
    mutable std::mutex reportMutex;

public:
    /**
     * Construct report manager.
     * @param format Default output format.
     * @param destPath Output destination directory.
     */
    ReportManager(ReportFormat format = ReportFormat::JSON,
                  const std::string& destPath = "./reports/");

    /**
     * Destroy report manager.
     */
    ~ReportManager();

    /**
     * Set output format.
     * @param format Output format enum.
     */
    void setOutputFormat(ReportFormat format);

    /**
     * Set destination path.
     * @param path Output destination path.
     */
    void setDestinationPath(const std::string& path);

    /**
     * Get output format.
     * @return Format enum.
     */
    ReportFormat getOutputFormat() const;

    /**
     * Get destination path.
     * @return Output path string.
     */
    std::string getDestinationPath() const;

    /**
     * Generate and write report using configured defaults.
     * @param report Completed analysis report.
     */
    void generateReport(const std::shared_ptr<AnalysisReport>& report);

    /**
     * Write report using explicit file name.
     * @param report Completed analysis report.
     * @param fileName Output file name.
     */
    void writeReportToFile(const std::shared_ptr<AnalysisReport>& report,
                           const std::string& fileName);

    /**
     * Format report as JSON text.
     * @param report Completed report.
     * @return JSON payload.
     */
    std::string formatReportAsJSON(const std::shared_ptr<AnalysisReport>& report) const;

    /**
     * Format report as CSV text.
     * @param report Completed report.
     * @return CSV payload.
     */
    std::string formatReportAsCSV(const std::shared_ptr<AnalysisReport>& report) const;

    /**
     * Format report as plain text.
     * @param report Completed report.
     * @return Plain text payload.
     */
    std::string formatReportAsTXT(const std::shared_ptr<AnalysisReport>& report) const;

    /**
     * Format report as XML.
     * @param report Completed report.
     * @return XML payload.
     */
    std::string formatReportAsXML(const std::shared_ptr<AnalysisReport>& report) const;

    /**
     * Format report as HTML.
     * @param report Completed report.
     * @return HTML payload.
     */
    std::string formatReportAsHTML(const std::shared_ptr<AnalysisReport>& report) const;

    /**
     * Summarize violations by rule id.
     * @param violations Input violations.
     * @return Rule count map.
     */
    std::map<std::string, int> summariseByRule(
        const std::vector<std::shared_ptr<Violation>>& violations) const;

    /**
     * Summarize violations by file path.
     * @param violations Input violations.
     * @return File count map.
     */
    std::map<std::string, int> summariseByFile(
        const std::vector<std::shared_ptr<Violation>>& violations) const;

    /**
     * Summarize violations by severity.
     * @param violations Input violations.
     * @return Severity count map.
     */
    std::map<std::string, int> summariseBySeverity(
        const std::vector<std::shared_ptr<Violation>>& violations) const;

    /**
     * Get filename extension for configured format.
     * @return Extension string.
     */
    std::string getFormatExtension() const;
};

#endif
