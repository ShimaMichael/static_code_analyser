#include "Token.hpp"
#include <sstream>

Token::Token(TokenType type, const std::string& lexeme, int line, int column)
    : type(type), lexeme(lexeme), line(line), column(column) {}

Token::~Token() {}

TokenType Token::getType() const {
    return type;
}

std::string Token::getLexeme() const {
    return lexeme;
}

int Token::getLine() const {
    return line;
}

int Token::getColumn() const {
    return column;
}

bool Token::isType(TokenType targetType) const {
    return type == targetType;
}

std::string Token::toString() const {
    std::ostringstream oss;
    oss << "Token(" << static_cast<int>(type) << ", '" << lexeme 
        << "', line " << line << ", col " << column << ")";
    return oss.str();
}