#ifndef ASTPARSER_HPP
#define ASTPARSER_HPP

#include <vector>
#include <memory>
#include <string>
#include "../Tokens/Token.hpp"
#include "../AST/ASTNode.hpp"

class ASTParser {
private:
    std::vector<std::shared_ptr<Token>> tokens;
    size_t currentPos;

    // Helper methods
    std::shared_ptr<Token> current() const;
    std::shared_ptr<Token> peek(int offset = 1) const;
    std::shared_ptr<Token> advance();
    bool match(TokenType type);
    bool check(TokenType type) const;
    void consume(TokenType type, const std::string& message);

    // Parsing methods
    std::shared_ptr<ASTNode> parseProgram();
    std::shared_ptr<ASTNode> parseStatement();
    std::shared_ptr<ASTNode> parseBlock();
    std::shared_ptr<ASTNode> parseFunctionDef();
    std::shared_ptr<ASTNode> parseClassDef();
    std::shared_ptr<ASTNode> parseExpression();
    std::shared_ptr<ASTNode> parseDeclaration();

public:
    ASTParser();
    ~ASTParser();

    // Main parsing
    std::shared_ptr<ASTNode> parse(const std::vector<std::shared_ptr<Token>>& tokenList);

    // Utility
    void reset();
    bool isAtEnd() const;
    int getPosition() const;
};

#endif // ASTPARSER_HPP
