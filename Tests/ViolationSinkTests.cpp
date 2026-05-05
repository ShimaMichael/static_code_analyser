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

TEST_CASE("ViolationSink ignores null violations", "[ViolationSink]") {
    ViolationSink sink;
    std::shared_ptr<Violation> nullViolation;

    REQUIRE_FALSE(sink.add(nullViolation));
    REQUIRE(sink.size() == 0);

    std::vector<std::shared_ptr<Violation>> list = {nullViolation};
    REQUIRE(sink.addAll(list) == 0);
    REQUIRE(sink.getViolations().empty());
}

TEST_CASE("ViolationSink keeps distinct violations when key fields differ", "[ViolationSink]") {
    auto rule = std::make_shared<DummyRuleForSink>();
    auto file = std::make_shared<SourceFile>("/tmp/z.cpp");

    auto sameMessageDifferentLine = std::make_shared<Violation>(
        "a", rule, file, 3, 1, "same", SeverityLevel::WARNING);
    auto sameLineDifferentMessage = std::make_shared<Violation>(
        "b", rule, file, 3, 1, "different", SeverityLevel::WARNING);

    ViolationSink sink;
    REQUIRE(sink.add(sameMessageDifferentLine));
    REQUIRE(sink.add(sameLineDifferentMessage));
    REQUIRE(sink.size() == 2);
}

TEST_CASE("ViolationSink deduplicates by rule and file fingerprint not violation id", "[ViolationSink]") {
    auto file = std::make_shared<SourceFile>("/tmp/shared.cpp");
    auto ruleA = std::make_shared<DummyRuleForSink>();
    auto ruleB = std::make_shared<DummyRuleForSink>();

    auto v1 = std::make_shared<Violation>("first-id", ruleA, file, 5, 8, "same-message", SeverityLevel::INFO);
    auto v2 = std::make_shared<Violation>("second-id", ruleB, file, 5, 8, "same-message", SeverityLevel::INFO);

    ViolationSink sink;
    REQUIRE(sink.add(v1));
    REQUIRE_FALSE(sink.add(v2));
    REQUIRE(sink.getViolations().front()->getId() == "first-id");
}
