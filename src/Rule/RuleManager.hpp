#ifndef RULEMANAGER_HPP
#define RULEMANAGER_HPP

#include <vector>
#include <map>
#include <memory>
#include <string>
#include "Rule.hpp"
#include "../Tokens/Token.hpp"
#include "../AST/ASTNode.hpp"
#include "../Analyser/AnalysisContext.hpp"
#include "../violation/Violation.hpp"
#include "../source/SourceFile.hpp"

class RuleManager {
private:
    std::vector<std::shared_ptr<Rule>> rules;
    std::map<std::string, std::shared_ptr<Rule>> ruleIndex; // By ID for quick lookup

public:
    RuleManager();
    ~RuleManager();

    // Rule registration
    void registerRule(std::shared_ptr<Rule> rule);
    void loadRules(const std::vector<std::shared_ptr<Rule>>& rulesToLoad);
    void unregisterRule(const std::string& ruleId);

    // Rule retrieval
    std::shared_ptr<Rule> getRule(const std::string& ruleId) const;
    const std::vector<std::shared_ptr<Rule>>& getRules() const;
    std::vector<std::shared_ptr<Rule>> getRulesByLanguage(LanguageType language) const;
    std::vector<std::shared_ptr<Rule>> getRulesByCategory(const std::string& category) const;
    std::vector<std::shared_ptr<Rule>> getRulesBySeverity(SeverityLevel severity) const;

    // Rule evaluation
    std::vector<std::shared_ptr<Violation>> applyRules(const AnalysisContext& context);
    std::vector<std::shared_ptr<Violation>> applyRules(
        const std::shared_ptr<ASTNode>& ast,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile);

    // Rule statistics
    int getRuleCount() const;
    void printRules() const;
};

#endif // RULEMANAGER_HPP
