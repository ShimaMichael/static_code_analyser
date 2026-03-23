#ifndef VIOLATION_HPP
#define VIOLATION_HPP

/**
 * @file Violation.hpp
 * @brief Violation data model emitted by rule execution.
 */

#include <string>
#include <memory>
#include "../source/SourceFile.hpp"

/** @brief Severity scale used for violations. */
enum class SeverityLevel {
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

class Rule;

/**
 * @class Violation
 * @brief Represents one rule finding at a concrete file location.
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
    /** @brief Construct violation object. */
    Violation(const std::string& id, std::shared_ptr<Rule> rule,
              std::shared_ptr<SourceFile> file, int line, int column,
              const std::string& message, SeverityLevel severity);
    /** @brief Destroy violation object. */
    ~Violation();

    /** @brief Get violation identifier. */
    std::string getId() const;
    /** @brief Get triggering rule. */
    std::shared_ptr<Rule> getRule() const;
    /** @brief Get file where violation occurred. */
    std::shared_ptr<SourceFile> getFile() const;
    /** @brief Get 1-based line number. */
    int getLine() const;
    /** @brief Get 1-based column number. */
    int getColumn() const;
    /** @brief Get human-readable message. */
    std::string getMessage() const;
    /** @brief Get severity enum value. */
    SeverityLevel getSeverity() const;
    /** @brief Get creation timestamp string. */
    std::string getTimestamp() const;

    /** @brief Get formatted one-line description. */
    std::string toString() const;
    /** @brief Get severity label string. */
    std::string getSeverityString() const;
};

#endif // VIOLATION_HPP
