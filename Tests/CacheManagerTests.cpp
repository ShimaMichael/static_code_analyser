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

TEST_CASE("CacheManager does not store entries when disabled", "[CacheManager]") {
    CacheManager cache(false, 10);

    std::vector<std::shared_ptr<Token>> tokens;
    tokens.push_back(std::make_shared<Token>(TokenType::IDENTIFIER, "name", 1, 1));
    auto ast = std::make_shared<ASTNode>(NodeType::PROGRAM, "root", 1, 1);

    auto rule = std::make_shared<DummyRuleForCache>();
    auto file = std::make_shared<SourceFile>("/tmp/disabled.cpp");
    std::vector<std::shared_ptr<Violation>> violations;
    violations.push_back(std::make_shared<Violation>(
        "v-disabled", rule, file, 1, 1, "msg", SeverityLevel::INFO));

    cache.storeTokens("disabled.cpp", tokens);
    cache.storeAST("disabled.cpp", ast);
    cache.storeViolations("disabled.cpp", violations);

    REQUIRE_FALSE(cache.hasTokens("disabled.cpp"));
    REQUIRE_FALSE(cache.hasAST("disabled.cpp"));
    REQUIRE_FALSE(cache.hasViolations("disabled.cpp"));
    REQUIRE(cache.getCacheSize() == 0);
}

TEST_CASE("CacheManager invalidate removes one file from all caches", "[CacheManager]") {
    CacheManager cache(true, 10);

    std::vector<std::shared_ptr<Token>> tokens;
    tokens.push_back(std::make_shared<Token>(TokenType::KEYWORD, "int", 1, 1));
    auto ast = std::make_shared<ASTNode>(NodeType::PROGRAM, "root", 1, 1);

    auto rule = std::make_shared<DummyRuleForCache>();
    auto file = std::make_shared<SourceFile>("/tmp/invalidate.cpp");
    std::vector<std::shared_ptr<Violation>> violations;
    violations.push_back(std::make_shared<Violation>(
        "v-invalidate", rule, file, 1, 1, "msg", SeverityLevel::INFO));

    cache.storeTokens("invalidate.cpp", tokens);
    cache.storeAST("invalidate.cpp", ast);
    cache.storeViolations("invalidate.cpp", violations);
    REQUIRE(cache.getCacheSize() == 3);

    cache.invalidate("invalidate.cpp");

    REQUIRE_FALSE(cache.hasTokens("invalidate.cpp"));
    REQUIRE_FALSE(cache.hasAST("invalidate.cpp"));
    REQUIRE_FALSE(cache.hasViolations("invalidate.cpp"));
    REQUIRE(cache.getCacheSize() == 0);
}

TEST_CASE("CacheManager disabling cache clears existing entries", "[CacheManager]") {
    CacheManager cache(true, 10);

    std::vector<std::shared_ptr<Token>> tokens;
    tokens.push_back(std::make_shared<Token>(TokenType::KEYWORD, "int", 1, 1));
    cache.storeTokens("toggle.cpp", tokens);
    REQUIRE(cache.hasTokens("toggle.cpp"));

    cache.setCacheEnabled(false);

    REQUIRE_FALSE(cache.isCacheEnabled());
    REQUIRE_FALSE(cache.hasTokens("toggle.cpp"));
    REQUIRE(cache.getTokens("toggle.cpp").empty());
    REQUIRE(cache.getCacheSize() == 0);
}

TEST_CASE("CacheManager invalidateAll clears all cache categories", "[CacheManager]") {
    CacheManager cache(true, 10);

    cache.storeTokens("a.cpp", {std::make_shared<Token>(TokenType::KEYWORD, "int", 1, 1)});
    cache.storeAST("b.cpp", std::make_shared<ASTNode>(NodeType::PROGRAM, "root", 1, 1));

    auto rule = std::make_shared<DummyRuleForCache>();
    auto file = std::make_shared<SourceFile>("/tmp/c.cpp");
    cache.storeViolations("c.cpp", {
        std::make_shared<Violation>("v-all", rule, file, 1, 1, "msg", SeverityLevel::INFO)
    });

    REQUIRE(cache.getCacheSize() == 3);

    cache.invalidateAll();

    REQUIRE(cache.getTokens("a.cpp").empty());
    REQUIRE(cache.getAST("b.cpp") == nullptr);
    REQUIRE(cache.getViolations("c.cpp").empty());
    REQUIRE(cache.getCacheSize() == 0);
}
