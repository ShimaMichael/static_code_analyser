#ifndef ASTPARSER_HPP
#define ASTPARSER_HPP

/**
 * Lightweight parser that constructs an AST from token streams.
 */

#include <vector>
#include <memory>
#include <string>
#include "../Tokens/Token.hpp"
#include "../AST/ASTNode.hpp"

/**
 * Stateful token parser for generating AST roots.
 */
class ASTParser {
private:
    std::vector<std::shared_ptr<Token>> tokens;
    size_t currentPos;

    /**
     * Get current token or null at end.
     * @return Current token.
     */
    std::shared_ptr<Token> current() const;
    /**
     * Peek ahead by an offset.
     * @param offset Lookahead distance.
     * @return Peeked token or null.
     */
    std::shared_ptr<Token> peek(int offset = 1) const;
    /**
     * Advance parser cursor and return previous current token.
     * @return Token consumed by advancing.
     */
    std::shared_ptr<Token> advance();
    /**
     * Match and consume token type if current token has that type.
     * @param type Token type to match.
     * @return True if matched and consumed.
     */
    bool match(TokenType type);
    /**
     * Check current token type without consuming.
     * @param type Token type to check.
     * @return True if current token matches.
     */
    bool check(TokenType type) const;
    /**
     * Consume expected token type or throw parse error.
     * @param type Expected token type.
     * @param message Error message on mismatch.
     */
    void consume(TokenType type, const std::string& message);

    /**
     * Parse whole program root.
     * @return Root node.
     */
    std::shared_ptr<ASTNode> parseProgram();
    /**
     * Parse a generic statement node.
     * @return Statement node.
     */
    std::shared_ptr<ASTNode> parseStatement();
    /**
     * Parse a block delimited by braces.
     * @return Block node.
     */
    std::shared_ptr<ASTNode> parseBlock();
    /**
     * Parse function definition structure.
     * @return Function definition node.
     */
    std::shared_ptr<ASTNode> parseFunctionDef();
    /**
     * Parse class definition structure.
     * @return Class definition node.
     */
    std::shared_ptr<ASTNode> parseClassDef();
    /**
     * Parse expression placeholder node.
     * @return Expression node.
     */
    std::shared_ptr<ASTNode> parseExpression();
    /**
     * Parse declaration placeholder node.
     * @return Declaration node.
     */
    std::shared_ptr<ASTNode> parseDeclaration();

public:
    /**
     * Construct parser with empty state.
     */
    ASTParser();
    /**
     * Destroy parser.
     */
    ~ASTParser();

    /**
     * Parse token list into AST.
     * @param tokenList Input token sequence.
     * @return AST root node or null on empty input.
     */
    std::shared_ptr<ASTNode> parse(const std::vector<std::shared_ptr<Token>>& tokenList);

    /**
     * Reset parser state and clear token storage.
     */
    void reset();
    /**
     * Check whether cursor reached end of token list.
     * @return True if parser is at end.
     */
    bool isAtEnd() const;
    /**
     * Get current cursor position.
     * @return Parser cursor index.
     */
    int getPosition() const;
};

#endif
