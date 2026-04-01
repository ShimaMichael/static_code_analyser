#ifndef RULEMANAGER_HPP
#define RULEMANAGER_HPP

/**
 * Rule registry and execution coordinator.
 */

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

/**
 * Manages rule lifecycle and applies rules to analysis inputs.
 */
class RuleManager {
private:
    std::vector<std::shared_ptr<Rule>> rules;
    std::map<std::string, std::shared_ptr<Rule>> ruleIndex;

public:
    /**
     * Construct rule manager.
     */
    RuleManager();

    /**
     * Destroy rule manager.
     */
    ~RuleManager();

    /**
     * Register one rule.
     * @param rule Rule instance.
     */
    void registerRule(std::shared_ptr<Rule> rule);

    /**
     * Register multiple rules.
     * @param rulesToLoad Rule list.
     */
    void loadRules(const std::vector<std::shared_ptr<Rule>>& rulesToLoad);

    /**
     * Unregister rule by id.
     * @param ruleId Rule id.
     */
    void unregisterRule(const std::string& ruleId);

    /**
     * Get rule by id.
     * @param ruleId Rule id.
     * @return Rule pointer or null.
     */
    std::shared_ptr<Rule> getRule(const std::string& ruleId) const;

    /**
     * Get all rules.
     * @return Immutable rule list.
     */
    const std::vector<std::shared_ptr<Rule>>& getRules() const;

    /**
     * Get rules for language.
     * @param language Language selector.
     * @return Matching rules.
     */
    std::vector<std::shared_ptr<Rule>> getRulesByLanguage(LanguageType language) const;

    /**
     * Get rules by category.
     * @param category Category value.
     * @return Matching rules.
     */
    std::vector<std::shared_ptr<Rule>> getRulesByCategory(const std::string& category) const;

    /**
     * Get rules by default severity.
     * @param severity Severity value.
     * @return Matching rules.
     */
    std::vector<std::shared_ptr<Rule>> getRulesBySeverity(SeverityLevel severity) const;

    /**
     * Apply rules using shared analysis context.
     * @param context Context object.
     * @return Produced violations.
     */
    std::vector<std::shared_ptr<Violation>> applyRules(const AnalysisContext& context);

    /**
     * Apply rules using legacy AST and token arguments.
     * @param ast AST root.
     * @param tokens Token stream.
     * @param sourceFile Source file.
     * @return Produced violations.
     */
    std::vector<std::shared_ptr<Violation>> applyRules(
        const std::shared_ptr<ASTNode>& ast,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile);

    /**
     * Get number of registered rules.
     * @return Rule count.
     */
    int getRuleCount() const;

    /**
     * Print registered rules.
     */
    void printRules() const;
};

#endif
