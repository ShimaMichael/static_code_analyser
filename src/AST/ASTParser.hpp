#ifndef ASTPARSER_HPP
#define ASTPARSER_HPP

/**
 * @file ASTParser.hpp
 * @brief Lightweight parser that constructs an AST from token streams.
 */

#include <vector>
#include <memory>
#include <string>
#include "../Tokens/Token.hpp"
#include "../AST/ASTNode.hpp"

/**
 * @class ASTParser
 * @brief Stateful token parser for generating AST roots.
 */
class ASTParser {
private:
    std::vector<std::shared_ptr<Token>> tokens;
    size_t currentPos;

    /** @brief Get current token or null at end. */
    std::shared_ptr<Token> current() const;
    /** @brief Peek ahead by @p offset tokens. */
    std::shared_ptr<Token> peek(int offset = 1) const;
    /** @brief Advance parser cursor and return previous current token. */
    std::shared_ptr<Token> advance();
    /** @brief Match and consume token type if current token has that type. */
    bool match(TokenType type);
    /** @brief Check current token type without consuming. */
    bool check(TokenType type) const;
    /** @brief Consume expected token type or throw parse error. */
    void consume(TokenType type, const std::string& message);

    /** @brief Parse whole program root. */
    std::shared_ptr<ASTNode> parseProgram();
    /** @brief Parse a generic statement node. */
    std::shared_ptr<ASTNode> parseStatement();
    /** @brief Parse a block delimited by braces. */
    std::shared_ptr<ASTNode> parseBlock();
    /** @brief Parse function definition structure. */
    std::shared_ptr<ASTNode> parseFunctionDef();
    /** @brief Parse class definition structure. */
    std::shared_ptr<ASTNode> parseClassDef();
    /** @brief Parse expression placeholder node. */
    std::shared_ptr<ASTNode> parseExpression();
    /** @brief Parse declaration placeholder node. */
    std::shared_ptr<ASTNode> parseDeclaration();

public:
    /** @brief Construct parser with empty state. */
    ASTParser();
    /** @brief Destroy parser. */
    ~ASTParser();

    /**
     * @brief Parse token list into AST.
     * @param tokenList Input token sequence.
     * @return AST root node or null on empty input.
     */
    std::shared_ptr<ASTNode> parse(const std::vector<std::shared_ptr<Token>>& tokenList);

    /** @brief Reset parser state and clear token storage. */
    void reset();
    /** @brief Check whether cursor reached end of token list. */
    bool isAtEnd() const;
    /** @brief Get current cursor position. */
    int getPosition() const;
};

#endif // ASTPARSER_HPP
