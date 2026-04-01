#ifndef ANALYSISREPORT_HPP
#define ANALYSISREPORT_HPP

/**
 * Analysis report data container and computed summary metrics.
 */

#include <string>
#include <vector>
#include <memory>
#include <map>
#include "../violation/Violation.hpp"
#include "../ProjectManager/Project.hpp"

class Rule;

/**
 * Aggregate report statistics produced after analysis completes.
 */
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

/**
 * Stores all violations and summary output for one analysis run.
 */
class AnalysisReport {
private:
    std::shared_ptr<Project> project;
    std::vector<std::shared_ptr<Violation>> violations;
    ReportSummary summary;
    std::string reportId;
    std::string generatedAt;

public:
    /**
     * Construct report object.
     * @param project Related project.
     * @param reportId Unique report id.
     */
    AnalysisReport(std::shared_ptr<Project> project, const std::string& reportId);

    /**
     * Destroy report object.
     */
    ~AnalysisReport();

    /**
     * Get associated project.
     * @return Project pointer.
     */
    std::shared_ptr<Project> getProject() const;

    /**
     * Get all violations.
     * @return Immutable violation list.
     */
    const std::vector<std::shared_ptr<Violation>>& getViolations() const;

    /**
     * Get computed summary.
     * @return Immutable summary struct.
     */
    const ReportSummary& getSummary() const;

    /**
     * Get report identifier.
     * @return Report id string.
     */
    std::string getReportId() const;

    /**
     * Get report generation timestamp.
     * @return Timestamp string.
     */
    std::string getGeneratedAt() const;

    /**
     * Add one violation.
     * @param violation Violation object.
     */
    void addViolation(std::shared_ptr<Violation> violation);

    /**
     * Get total violation count.
     * @return Violation count.
     */
    int getViolationCount() const;

    /**
     * Get violations by severity.
     * @param severity Target severity.
     * @return Matching violations.
     */
    std::vector<std::shared_ptr<Violation>> getViolationsBySeverity(
        SeverityLevel severity) const;

    /**
     * Get violations by file path.
     * @param filePath Target file path.
     * @return Matching violations.
     */
    std::vector<std::shared_ptr<Violation>> getViolationsByFile(
        const std::string& filePath) const;

    /**
     * Generate summary fields.
     * @param analysisTimeMs End-to-end wall clock time.
     */
    void generateSummary(long analysisTimeMs);

    /**
     * Get formatted summary string.
     * @return Summary text.
     */
    std::string getSummaryString() const;

    /**
     * Get formatted report description.
     * @return String form.
     */
    std::string toString() const;
};

#endif
