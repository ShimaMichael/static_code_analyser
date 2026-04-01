#include "catch.hpp"
#include "../src/Analyser/AstIndex.hpp"
#include "../src/AST/ASTNode.hpp"
#include <memory>

TEST_CASE("AstIndex builds node counts and depth", "[AstIndex]") {
    auto root = std::make_shared<ASTNode>(NodeType::PROGRAM, "root", 1, 1);
    auto fn = std::make_shared<ASTNode>(NodeType::FUNCTION_DEF, "f", 2, 1);
    auto block = std::make_shared<ASTNode>(NodeType::BLOCK, "b", 3, 1);

    root->addChild(fn);
    fn->addChild(block);

    AstIndex index(root);

    REQUIRE(index.hasRoot());
    REQUIRE(index.getRoot() == root);
    REQUIRE(index.getTotalNodeCount() == 3);
    REQUIRE(index.getNodeCount(NodeType::PROGRAM) == 1);
    REQUIRE(index.getNodeCount(NodeType::FUNCTION_DEF) == 1);
    REQUIRE(index.getNodeCount(NodeType::BLOCK) == 1);
    REQUIRE(index.getMaxDepth() == 2);
}

TEST_CASE("AstIndex rebuild resets previous state", "[AstIndex]") {
    auto root1 = std::make_shared<ASTNode>(NodeType::PROGRAM, "p1", 1, 1);
    root1->addChild(std::make_shared<ASTNode>(NodeType::STATEMENT, "s", 2, 1));

    auto root2 = std::make_shared<ASTNode>(NodeType::PROGRAM, "p2", 1, 1);

    AstIndex index(root1);
    REQUIRE(index.getTotalNodeCount() == 2);

    index.rebuild(root2);
    REQUIRE(index.getTotalNodeCount() == 1);
    REQUIRE(index.getNodeCount(NodeType::STATEMENT) == 0);
}
