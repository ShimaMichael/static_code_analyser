#include "catch.hpp"
#include "../src/Tokens/Token.hpp"
#include <string>

TEST_CASE("Token exposes constructor values", "[Token]") {
    Token t(TokenType::IDENTIFIER, "value", 12, 7);

    REQUIRE(t.getType() == TokenType::IDENTIFIER);
    REQUIRE(t.getLexeme() == "value");
    REQUIRE(t.getLine() == 12);
    REQUIRE(t.getColumn() == 7);
}

TEST_CASE("Token isType and toString are usable", "[Token]") {
    Token t(TokenType::NUMBER, "42", 2, 4);

    REQUIRE(t.isType(TokenType::NUMBER));
    REQUIRE_FALSE(t.isType(TokenType::KEYWORD));
    REQUIRE(t.toString().find("42") != std::string::npos);
}
