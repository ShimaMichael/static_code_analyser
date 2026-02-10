#include "catch.hpp"
#include "../src/cache/CacheManager.hpp"
#include "../src/Rule/Rule.hpp"
#include "../src/source/SourceFile.hpp"
#include "../src/Tokens/Token.hpp"
#include "../src/AST/ASTNode.hpp"
#include "../src/violation/Violation.hpp"
#include <memory>
#include <vector>

class DummyRuleForCache : public Rule {
public:
    DummyRuleForCache()
        : Rule("dummy-cache", "DummyCache", "Test rule", "TEST", SeverityLevel::INFO,
               ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>&,
        const std::shared_ptr<SourceFile>&) override {
        return {};
    }
};

TEST_CASE("CacheManager stores and retrieves tokens", "[CacheManager]") {
    CacheManager cache(true, 10);

    std::vector<std::shared_ptr<Token>> tokens;
    tokens.push_back(std::make_shared<Token>(TokenType::KEYWORD, "int", 1, 1));

    cache.storeTokens("a.cpp", tokens);
    REQUIRE(cache.hasTokens("a.cpp"));
    REQUIRE(cache.getTokens("a.cpp").size() == 1);
}

TEST_CASE("CacheManager stores AST and violations", "[CacheManager]") {
    CacheManager cache(true, 10);

    auto ast = std::make_shared<ASTNode>(NodeType::PROGRAM, "root", 1, 1);
    cache.storeAST("b.cpp", ast);
    REQUIRE(cache.hasAST("b.cpp"));
    REQUIRE(cache.getAST("b.cpp") != nullptr);

    auto rule = std::make_shared<DummyRuleForCache>();
    auto file = std::make_shared<SourceFile>("/tmp/b.cpp");
    std::vector<std::shared_ptr<Violation>> violations;
    violations.push_back(std::make_shared<Violation>(
        "v-cache", rule, file, 1, 1, "msg", SeverityLevel::INFO));

    cache.storeViolations("b.cpp", violations);
    REQUIRE(cache.hasViolations("b.cpp"));
    REQUIRE(cache.getViolations("b.cpp").size() == 1);
}
