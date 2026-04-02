#include "catch.hpp"
#include "../src/Analyser/ViolationSink.hpp"
#include "../src/Rule/Rule.hpp"
#include "../src/source/SourceFile.hpp"
#include <memory>
#include <vector>

class DummyRuleForSink : public Rule {
public:
    DummyRuleForSink()
        : Rule("dummy", "Dummy", "Test rule", "TEST", SeverityLevel::INFO,
               ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>&,
        const std::shared_ptr<SourceFile>&) override {
        return {};
    }
};

TEST_CASE("ViolationSink deduplicates identical violations", "[ViolationSink]") {
    auto rule = std::make_shared<DummyRuleForSink>();
    auto file = std::make_shared<SourceFile>("/tmp/x.cpp");

    auto v1 = std::make_shared<Violation>("v1", rule, file, 10, 2, "same-message", SeverityLevel::WARNING);
    auto v2 = std::make_shared<Violation>("v2", rule, file, 10, 2, "same-message", SeverityLevel::WARNING);

    ViolationSink sink;
    REQUIRE(sink.add(v1));
    REQUIRE_FALSE(sink.add(v2));
    REQUIRE(sink.size() == 1);
}

TEST_CASE("ViolationSink addAll returns inserted count", "[ViolationSink]") {
    auto rule = std::make_shared<DummyRuleForSink>();
    auto file = std::make_shared<SourceFile>("/tmp/y.cpp");

    auto v1 = std::make_shared<Violation>("a", rule, file, 1, 1, "m1", SeverityLevel::INFO);
    auto v2 = std::make_shared<Violation>("b", rule, file, 2, 1, "m2", SeverityLevel::INFO);

    ViolationSink sink;
    std::vector<std::shared_ptr<Violation>> list = {v1, v2};
    REQUIRE(sink.addAll(list) == 2);
    REQUIRE(sink.size() == 2);
}
