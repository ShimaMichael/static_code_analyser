#ifndef RULE_HPP
#define RULE_HPP

/**
 * @file Rule.hpp
 * @brief Base rule contract and shared enum definitions.
 */

#include <string>
#include <vector>
#include <memory>
#include "../AST/ASTNode.hpp"
#include "../Tokens/Token.hpp"
#include "../violation/Violation.hpp"

class AnalysisContext;
class ViolationSink;

/** @brief Classification for reported issue domain. */
enum class ViolationType {
    STYLE,
    PERFORMANCE,
    SECURITY,
    COMPLEXITY,
    NAMING,
    DOCUMENTATION
};

/** @brief Supported source language selector for rules. */
enum class LanguageType {
    PYTHON,
    JAVA,
    CPP,
    JAVASCRIPT,
    CSHARP,
    UNKNOWN
};

/**
 * @class Rule
 * @brief Abstract base for all static analysis rules.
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
    /** @brief Construct rule with metadata and defaults. */
    Rule(const std::string& id, const std::string& name,
         const std::string& description, const std::string& category,
         SeverityLevel severity, ViolationType violationType,
         LanguageType appliesToLanguage);
    
    /** @brief Destroy rule instance. */
    virtual ~Rule();

    /** @brief Get unique rule identifier. */
    std::string getId() const;
    /** @brief Get human-readable rule name. */
    std::string getName() const;
    /** @brief Get rule description. */
    std::string getDescription() const;
    /** @brief Get rule category label. */
    std::string getCategory() const;
    /** @brief Get default severity. */
    SeverityLevel getSeverity() const;
    /** @brief Get violation type domain. */
    ViolationType getViolationType() const;
    /** @brief Get language this rule applies to. */
    LanguageType getAppliesToLanguage() const;

    /**
     * @brief Legacy evaluation entrypoint used by existing rules.
     * @return Violations produced by the rule.
     */
    virtual std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>& ast,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) = 0;

    /**
     * @brief Preferred execution entrypoint with shared context/sink.
     */
    virtual void run(const AnalysisContext& context, ViolationSink& sink);

    /** @brief Get compact string form for logging/debugging. */
    virtual std::string toString() const;
};

#endif // RULE_HPP
