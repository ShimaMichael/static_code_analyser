#include "Violation.hpp"
#include "../Rule/Rule.hpp"
#include <sstream>
#include <chrono>
#include <iomanip>

Violation::Violation(const std::string& id, std::shared_ptr<Rule> rule,
                     std::shared_ptr<SourceFile> file, int line, int column,
                     const std::string& message, SeverityLevel severity)
    : id(id), rule(rule), file(file), line(line), column(column),
      message(message), severity(severity) {
    
    // Generate timestamp
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    timestamp = oss.str();
}

Violation::~Violation() {}

std::string Violation::getId() const {
    return id;
}

std::shared_ptr<Rule> Violation::getRule() const {
    return rule;
}

std::shared_ptr<SourceFile> Violation::getFile() const {
    return file;
}

int Violation::getLine() const {
    return line;
}

int Violation::getColumn() const {
    return column;
}

std::string Violation::getMessage() const {
    return message;
}

SeverityLevel Violation::getSeverity() const {
    return severity;
}

std::string Violation::getTimestamp() const {
    return timestamp;
}

std::string Violation::getSeverityString() const {
    switch (severity) {
        case SeverityLevel::INFO:     return "INFO";
        case SeverityLevel::WARNING:  return "WARNING";
        case SeverityLevel::ERROR:    return "ERROR";
        case SeverityLevel::CRITICAL: return "CRITICAL";
        default:                      return "UNKNOWN";
    }
}

std::string Violation::toString() const {
    std::ostringstream oss;
    oss << getSeverityString() << " [" << id << "] at " 
        << file->getPath() << ":" << line << ":" << column 
        << " - " << message;
    return oss.str();
}
