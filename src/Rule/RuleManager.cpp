#include "RuleManager.hpp"
#include "../Analyser/ViolationSink.hpp"
#include <algorithm>
#include <iostream>

RuleManager::RuleManager() {}

RuleManager::~RuleManager() {
    rules.clear();
    ruleIndex.clear();
}

void RuleManager::registerRule(std::shared_ptr<Rule> rule) {
    if (!rule) return;
    
    // Check if rule already registered
    if (ruleIndex.find(rule->getId()) != ruleIndex.end()) {
        return; // Rule already exists
    }
    
    rules.push_back(rule);
    ruleIndex[rule->getId()] = rule;
}

void RuleManager::loadRules(const std::vector<std::shared_ptr<Rule>>& rulesToLoad) {
    for (const auto& rule : rulesToLoad) {
        registerRule(rule);
    }
}

void RuleManager::unregisterRule(const std::string& ruleId) {
    auto it = ruleIndex.find(ruleId);
    if (it != ruleIndex.end()) {
        auto rule = it->second;
        ruleIndex.erase(it);
        rules.erase(std::remove(rules.begin(), rules.end(), rule), rules.end());
    }
}

std::shared_ptr<Rule> RuleManager::getRule(const std::string& ruleId) const {
    auto it = ruleIndex.find(ruleId);
    if (it != ruleIndex.end()) {
        return it->second;
    }
    return nullptr;
}

const std::vector<std::shared_ptr<Rule>>& RuleManager::getRules() const {
    return rules;
}

std::vector<std::shared_ptr<Rule>> RuleManager::getRulesByLanguage(LanguageType language) const {
    std::vector<std::shared_ptr<Rule>> result;
    for (const auto& rule : rules) {
        if (rule->getAppliesToLanguage() == language) {
            result.push_back(rule);
        }
    }
    return result;
}

std::vector<std::shared_ptr<Rule>> RuleManager::getRulesByCategory(const std::string& category) const {
    std::vector<std::shared_ptr<Rule>> result;
    for (const auto& rule : rules) {
        if (rule->getCategory() == category) {
            result.push_back(rule);
        }
    }
    return result;
}

std::vector<std::shared_ptr<Rule>> RuleManager::getRulesBySeverity(SeverityLevel severity) const {
    std::vector<std::shared_ptr<Rule>> result;
    for (const auto& rule : rules) {
        if (rule->getSeverity() == severity) {
            result.push_back(rule);
        }
    }
    return result;
}

std::vector<std::shared_ptr<Violation>> RuleManager::applyRules(
    const AnalysisContext& context) {

    ViolationSink sink;

    for (const auto& rule : rules) {
        if (!rule) {
            continue;
        }

        try {
            rule->run(context, sink);
        } catch (const std::exception& e) {
            std::cerr << "Rule execution failed [" << rule->getId() << "]: "
                      << e.what() << std::endl;
        } catch (...) {
            std::cerr << "Rule execution failed [" << rule->getId()
                      << "]: unknown error" << std::endl;
        }
    }

    return sink.getViolations();
}

std::vector<std::shared_ptr<Violation>> RuleManager::applyRules(
    const std::shared_ptr<ASTNode>& ast,
    const std::vector<std::shared_ptr<Token>>& tokens,
    const std::shared_ptr<SourceFile>& sourceFile) {

    AnalysisContext context(sourceFile, ast, tokens);
    return applyRules(context);
}

int RuleManager::getRuleCount() const {
    return rules.size();
}

void RuleManager::printRules() const {
    std::cout << "=== Registered Rules (" << rules.size() << ") ===" << std::endl;
    for (const auto& rule : rules) {
        std::cout << "  " << rule->toString() << std::endl;
    }
}
