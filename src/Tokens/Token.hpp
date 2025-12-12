#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string>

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

class Token {
private:
    TokenType type;
    std::string lexeme;
    int line;
    int column;

public:
    Token(TokenType type, const std::string& lexeme, int line, int column);
    ~Token();

    // Getters
    TokenType getType() const;
    std::string getLexeme() const;
    int getLine() const;
    int getColumn() const;

    // Utility
    bool isType(TokenType targetType) const;
    std::string toString() const;
};

#endif // TOKEN_HPP
