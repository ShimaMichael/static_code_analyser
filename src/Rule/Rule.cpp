#include "Rule.hpp"
#include "../Analyser/AnalysisContext.hpp"
#include "../Analyser/ViolationSink.hpp"
#include <sstream>

Rule::Rule(const std::string& id, const std::string& name,
           const std::string& description, const std::string& category,
           SeverityLevel severity, ViolationType violationType,
           LanguageType appliesToLanguage)
    : id(id), name(name), description(description), category(category),
      severity(severity), violationType(violationType),
      appliesToLanguage(appliesToLanguage) {}

Rule::~Rule() {}

std::string Rule::getId() const {
    return id;
}

std::string Rule::getName() const {
    return name;
}

std::string Rule::getDescription() const {
    return description;
}

std::string Rule::getCategory() const {
    return category;
}

SeverityLevel Rule::getSeverity() const {
    return severity;
}

ViolationType Rule::getViolationType() const {
    return violationType;
}

LanguageType Rule::getAppliesToLanguage() const {
    return appliesToLanguage;
}

std::string Rule::toString() const {
    std::ostringstream oss;
    oss << "Rule(" << id << ", " << name << ", " << category << ")";
    return oss.str();
}

void Rule::run(const AnalysisContext& context, ViolationSink& sink) {
    const auto violations = evaluate(
        context.getAst(),
        context.getLegacyTokens(),
        context.getSourceFile());
    sink.addAll(violations);
}
