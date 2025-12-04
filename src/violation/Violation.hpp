#ifndef VIOLATION_HPP
#define VIOLATION_HPP

#include <string>
#include <memory>
#include "../source/SourceFile.hpp"

enum class SeverityLevel {
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

class Rule; // Forward declaration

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
    Violation(const std::string& id, std::shared_ptr<Rule> rule,
              std::shared_ptr<SourceFile> file, int line, int column,
              const std::string& message, SeverityLevel severity);
    ~Violation();

    // Getters
    std::string getId() const;
    std::shared_ptr<Rule> getRule() const;
    std::shared_ptr<SourceFile> getFile() const;
    int getLine() const;
    int getColumn() const;
    std::string getMessage() const;
    SeverityLevel getSeverity() const;
    std::string getTimestamp() const;

    // Utility
    std::string toString() const;
    std::string getSeverityString() const;
};

#endif // VIOLATION_HPP
