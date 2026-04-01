#ifndef VIOLATION_HPP
#define VIOLATION_HPP

/**
 * Violation data model emitted by rule execution.
 */

#include <string>
#include <memory>
#include "../source/SourceFile.hpp"

/**
 * Severity scale used for violations.
 */
enum class SeverityLevel {
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

class Rule;

/**
 * Represents one rule finding at a concrete file location.
 */
class Violation {
private:
    std::string id;
    std::shared_ptr<Rule> rule;
    std::shared_ptr<SourceFile> file;
    int line;
    int column;
    std::string message;
    SeverityLevel severity;
    std::string timestamp;

public:
    /**
     * Construct violation object.
     * @param id Violation identifier.
     * @param rule Triggering rule.
     * @param file Source file.
     * @param line 1-based source line.
     * @param column 1-based source column.
     * @param message Human-readable message.
     * @param severity Severity level.
     */
    Violation(const std::string& id, std::shared_ptr<Rule> rule,
              std::shared_ptr<SourceFile> file, int line, int column,
              const std::string& message, SeverityLevel severity);

    /**
     * Destroy violation object.
     */
    ~Violation();

    /**
     * Get violation identifier.
     * @return Violation id.
     */
    std::string getId() const;

    /**
     * Get triggering rule.
     * @return Rule pointer.
     */
    std::shared_ptr<Rule> getRule() const;

    /**
     * Get file where violation occurred.
     * @return Source file pointer.
     */
    std::shared_ptr<SourceFile> getFile() const;

    /**
     * Get 1-based line number.
     * @return Line number.
     */
    int getLine() const;

    /**
     * Get 1-based column number.
     * @return Column number.
     */
    int getColumn() const;

    /**
     * Get human-readable message.
     * @return Violation message.
     */
    std::string getMessage() const;

    /**
     * Get severity enum value.
     * @return Severity value.
     */
    SeverityLevel getSeverity() const;

    /**
     * Get creation timestamp string.
     * @return Timestamp value.
     */
    std::string getTimestamp() const;

    /**
     * Get formatted one-line description.
     * @return Display string.
     */
    std::string toString() const;

    /**
     * Get severity label string.
     * @return Severity text.
     */
    std::string getSeverityString() const;
};

#endif
