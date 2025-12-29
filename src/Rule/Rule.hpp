#ifndef RULE_HPP
#define RULE_HPP

#include <string>
#include <vector>
#include <memory>
#include "../AST/ASTNode.hpp"
#include "../Tokens/Token.hpp"
#include "../violation/Violation.hpp"

class AnalysisContext;
class ViolationSink;

enum class ViolationType {
    STYLE,
    PERFORMANCE,
    SECURITY,
    COMPLEXITY,
    NAMING,
    DOCUMENTATION
};

enum class LanguageType {
    PYTHON,
    JAVA,
    CPP,
    JAVASCRIPT,
    CSHARP,
    UNKNOWN
};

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
    Rule(const std::string& id, const std::string& name,
         const std::string& description, const std::string& category,
         SeverityLevel severity, ViolationType violationType,
         LanguageType appliesToLanguage);
    
    virtual ~Rule();

    // Getters
    std::string getId() const;
    std::string getName() const;
    std::string getDescription() const;
    std::string getCategory() const;
    SeverityLevel getSeverity() const;
    ViolationType getViolationType() const;
    LanguageType getAppliesToLanguage() const;

    // Core evaluation logic - to be overridden by subclasses
    virtual std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>& ast,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) = 0;

    virtual void run(const AnalysisContext& context, ViolationSink& sink);

    // Utility
    virtual std::string toString() const;
};

#endif // RULE_HPP
