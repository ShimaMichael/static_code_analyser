#include "catch.hpp"
#include "../src/Analyser/AnalysisContext.hpp"
#include "../src/AST/ASTNode.hpp"
#include "../src/Tokens/Token.hpp"
#include "../src/source/SourceFile.hpp"
#include <memory>

TEST_CASE("AnalysisContext stores file, AST, and tokens", "[AnalysisContext]") {
    auto file = std::make_shared<SourceFile>("/tmp/test.cpp");
    auto root = std::make_shared<ASTNode>(NodeType::PROGRAM, "program", 1, 1);

    std::vector<std::shared_ptr<Token>> tokens;
    tokens.push_back(std::make_shared<Token>(TokenType::KEYWORD, "int", 1, 1));

    AnalysisContext ctx(file, root, tokens);

    REQUIRE(ctx.getSourceFile() == file);
    REQUIRE(ctx.getAst() == root);
    REQUIRE(ctx.getLegacyTokens().size() == 1);
    REQUIRE(ctx.getLegacyTokens()[0]->getLexeme() == "int");
    REQUIRE(ctx.getAstIndex().hasRoot());
    REQUIRE(ctx.getAstIndex().getTotalNodeCount() == 1);
}
