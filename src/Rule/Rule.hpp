#ifndef RULE_HPP
#define RULE_HPP

/**
 * Base rule contract and shared enum definitions.
 */

#include <string>
#include <vector>
#include <memory>
#include "../AST/ASTNode.hpp"
#include "../Tokens/Token.hpp"
#include "../violation/Violation.hpp"

class AnalysisContext;
class ViolationSink;

/**
 * Classification for reported issue domain.
 */
enum class ViolationType {
    STYLE,
    PERFORMANCE,
    SECURITY,
    COMPLEXITY,
    NAMING,
    DOCUMENTATION
};

/**
 * Supported source language selector for rules.
 */
enum class LanguageType {
    PYTHON,
    JAVA,
    CPP,
    JAVASCRIPT,
    CSHARP,
    UNKNOWN
};

/**
 * Abstract base for all static analysis rules.
 */
class Rule : public std::enable_shared_from_this<Rule> {
private:
    std::string id;
    std::string name;
    std::string description;
    std::string category;
    SeverityLevel severity;
    ViolationType violationType;
    LanguageType appliesToLanguage;

public:
    /**
     * Construct rule with metadata and defaults.
     * @param id Unique rule id.
     * @param name Human-readable rule name.
     * @param description Rule description.
     * @param category Rule category.
     * @param severity Default severity level.
     * @param violationType Violation domain type.
     * @param appliesToLanguage Target language selector.
     */
    Rule(const std::string& id, const std::string& name,
         const std::string& description, const std::string& category,
         SeverityLevel severity, ViolationType violationType,
         LanguageType appliesToLanguage);

    /**
     * Destroy rule instance.
     */
    virtual ~Rule();

    /**
     * Get unique rule identifier.
     * @return Rule id.
     */
    std::string getId() const;

    /**
     * Get human-readable rule name.
     * @return Rule name.
     */
    std::string getName() const;

    /**
     * Get rule description.
     * @return Description text.
     */
    std::string getDescription() const;

    /**
     * Get rule category label.
     * @return Category string.
     */
    std::string getCategory() const;

    /**
     * Get default severity.
     * @return Severity enum.
     */
    SeverityLevel getSeverity() const;

    /**
     * Get violation type domain.
     * @return Violation type.
     */
    ViolationType getViolationType() const;

    /**
     * Get language this rule applies to.
     * @return Language selector.
     */
    LanguageType getAppliesToLanguage() const;

    /**
     * Legacy evaluation entrypoint used by existing rules.
     * @param ast AST root for file.
     * @param tokens Token stream for file.
     * @param sourceFile File metadata and content.
     * @return Violations produced by the rule.
     */
    virtual std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>& ast,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) = 0;

    /**
     * Preferred execution entrypoint with shared context/sink.
     * @param context Shared analysis context.
     * @param sink Deduplicating sink for emitted violations.
     */
    virtual void run(const AnalysisContext& context, ViolationSink& sink);

    /**
     * Get compact string form for logging/debugging.
     * @return Formatted rule description.
     */
    virtual std::string toString() const;
};

#endif
