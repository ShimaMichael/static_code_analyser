#ifndef TOKEN_HPP
#define TOKEN_HPP

/**
 * Lexical token model used by the tokenizer and parser.
 */

#include <string>

/**
 * Supported token categories.
 */
enum class TokenType {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    STRING,
    OPERATOR,
    PUNCTUATION,
    WHITESPACE,
    COMMENT,
    UNKNOWN
};

/**
 * Immutable token with source location.
 */
class Token {
private:
    TokenType type;
    std::string lexeme;
    int line;
    int column;

public:
    /**
     * Construct token object.
     * @param type Token category.
     * @param lexeme Token text.
     * @param line 1-based line number.
     * @param column 1-based column number.
     */
    Token(TokenType type, const std::string& lexeme, int line, int column);

    /**
     * Destroy token object.
     */
    ~Token();

    /**
     * Get token type.
     * @return Token category.
     */
    TokenType getType() const;

    /**
     * Get token text.
     * @return Lexeme text.
     */
    std::string getLexeme() const;

    /**
     * Get 1-based line number.
     * @return Line value.
     */
    int getLine() const;

    /**
     * Get 1-based column number.
     * @return Column value.
     */
    int getColumn() const;

    /**
     * Check whether token type matches.
     * @param targetType Type to compare.
     * @return True if equal.
     */
    bool isType(TokenType targetType) const;

    /**
     * Get formatted token string.
     * @return String form.
     */
    std::string toString() const;
};

#endif
