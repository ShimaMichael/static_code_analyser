#include "Tokeniser.hpp"
#include <cctype>
#include <iostream>
#include <algorithm>

Tokeniser::Tokeniser(Language lang) : language(lang) {
    initKeywords();
}

Tokeniser::~Tokeniser() {}

void Tokeniser::initKeywords() {
    // C++ keywords
    keywordMap = {
        {"auto", TokenType::KEYWORD},
        {"break", TokenType::KEYWORD},
        {"case", TokenType::KEYWORD},
        {"char", TokenType::KEYWORD},
        {"class", TokenType::KEYWORD},
        {"const", TokenType::KEYWORD},
        {"continue", TokenType::KEYWORD},
        {"default", TokenType::KEYWORD},
        {"delete", TokenType::KEYWORD},
        {"do", TokenType::KEYWORD},
        {"double", TokenType::KEYWORD},
        {"else", TokenType::KEYWORD},
        {"enum", TokenType::KEYWORD},
        {"extern", TokenType::KEYWORD},
        {"false", TokenType::KEYWORD},
        {"float", TokenType::KEYWORD},
        {"for", TokenType::KEYWORD},
        {"friend", TokenType::KEYWORD},
        {"goto", TokenType::KEYWORD},
        {"if", TokenType::KEYWORD},
        {"inline", TokenType::KEYWORD},
        {"int", TokenType::KEYWORD},
        {"long", TokenType::KEYWORD},
        {"namespace", TokenType::KEYWORD},
        {"new", TokenType::KEYWORD},
        {"operator", TokenType::KEYWORD},
        {"private", TokenType::KEYWORD},
        {"protected", TokenType::KEYWORD},
        {"public", TokenType::KEYWORD},
        {"register", TokenType::KEYWORD},
        {"return", TokenType::KEYWORD},
        {"short", TokenType::KEYWORD},
        {"signed", TokenType::KEYWORD},
        {"sizeof", TokenType::KEYWORD},
        {"static", TokenType::KEYWORD},
        {"struct", TokenType::KEYWORD},
        {"switch", TokenType::KEYWORD},
        {"template", TokenType::KEYWORD},
        {"this", TokenType::KEYWORD},
        {"throw", TokenType::KEYWORD},
        {"true", TokenType::KEYWORD},
        {"try", TokenType::KEYWORD},
        {"typedef", TokenType::KEYWORD},
        {"union", TokenType::KEYWORD},
        {"unsigned", TokenType::KEYWORD},
        {"using", TokenType::KEYWORD},
        {"virtual", TokenType::KEYWORD},
        {"void", TokenType::KEYWORD},
        {"volatile", TokenType::KEYWORD},
        {"while", TokenType::KEYWORD}
    };
}

bool Tokeniser::isDigit(char c) const {
    return std::isdigit(c);
}

bool Tokeniser::isAlpha(char c) const {
    return std::isalpha(c) || c == '_';
}

bool Tokeniser::isAlphaNumeric(char c) const {
    return std::isalnum(c) || c == '_';
}

bool Tokeniser::isOperatorChar(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' ||
           c == '=' || c == '<' || c == '>' || c == '!' || c == '&' ||
           c == '|' || c == '^' || c == '~' || c == '?';
}

bool Tokeniser::isPunctuation(char c) const {
    return c == '(' || c == ')' || c == '{' || c == '}' ||
           c == '[' || c == ']' || c == ';' || c == ',' || c == '.';
}

bool Tokeniser::isKeyword(const std::string& word) const {
    return keywordMap.find(word) != keywordMap.end();
}

TokenType Tokeniser::identifyKeywordOrIdentifier(const std::string& lexeme) {
    if (isKeyword(lexeme)) {
        return TokenType::KEYWORD;
    }
    return TokenType::IDENTIFIER;
}

std::vector<std::shared_ptr<Token>> Tokeniser::tokenize(const std::shared_ptr<SourceFile>& file) {
    if (!file) return std::vector<std::shared_ptr<Token>>();
    
    file->loadContent();
    return tokenizeString(file->getContent());
}

std::vector<std::shared_ptr<Token>> Tokeniser::tokenizeString(const std::string& code) {
    std::vector<std::shared_ptr<Token>> tokens;
    
    int line = 1;
    int column = 1;
    size_t i = 0;

    while (i < code.length()) {
        char c = code[i];

        // Whitespace
        if (std::isspace(c)) {
            if (c == '\n') {
                line++;
                column = 1;
            } else {
                column++;
            }
            i++;
            continue;
        }

        // Comments (C++ style)
        if (c == '/' && i + 1 < code.length()) {
            // Single-line comment
            if (code[i + 1] == '/') {
                while (i < code.length() && code[i] != '\n') {
                    i++;
                }
                continue;
            }
            // Multi-line comment
            if (code[i + 1] == '*') {
                i += 2;
                while (i + 1 < code.length()) {
                    if (code[i] == '*' && code[i + 1] == '/') {
                        i += 2;
                        break;
                    }
                    if (code[i] == '\n') {
                        line++;
                        column = 1;
                    }
                    i++;
                }
                continue;
            }
        }

        // String literals
        if (c == '"') {
            int startLine = line;
            int startCol = column;
            std::string lexeme;
            lexeme += c;
            i++;
            column++;

            while (i < code.length() && code[i] != '"') {
                if (code[i] == '\\' && i + 1 < code.length()) {
                    lexeme += code[i];
                    lexeme += code[i + 1];
                    i += 2;
                    column += 2;
                } else {
                    lexeme += code[i];
                    if (code[i] == '\n') {
                        line++;
                        column = 1;
                    } else {
                        column++;
                    }
                    i++;
                }
            }

            if (i < code.length()) {
                lexeme += code[i];
                i++;
                column++;
            }

            tokens.push_back(std::make_shared<Token>(TokenType::STRING, lexeme, startLine, startCol));
            continue;
        }

        // Character literals
        if (c == '\'') {
            int startLine = line;
            int startCol = column;
            std::string lexeme;
            lexeme += c;
            i++;
            column++;

            while (i < code.length() && code[i] != '\'') {
                lexeme += code[i];
                if (code[i] == '\\') {
                    i++;
                    if (i < code.length()) {
                        lexeme += code[i];
                    }
                }
                i++;
                column++;
            }

            if (i < code.length()) {
                lexeme += code[i];
                i++;
                column++;
            }

            tokens.push_back(std::make_shared<Token>(TokenType::STRING, lexeme, startLine, startCol));
            continue;
        }

        // Numbers
        if (isDigit(c)) {
            int startLine = line;
            int startCol = column;
            std::string lexeme;

            while (i < code.length() && (isDigit(code[i]) || code[i] == '.')) {
                lexeme += code[i];
                i++;
                column++;
            }

            tokens.push_back(std::make_shared<Token>(TokenType::NUMBER, lexeme, startLine, startCol));
            continue;
        }

        // Identifiers and keywords
        if (isAlpha(c)) {
            int startLine = line;
            int startCol = column;
            std::string lexeme;

            while (i < code.length() && isAlphaNumeric(code[i])) {
                lexeme += code[i];
                i++;
                column++;
            }

            TokenType type = identifyKeywordOrIdentifier(lexeme);
            tokens.push_back(std::make_shared<Token>(type, lexeme, startLine, startCol));
            continue;
        }

        // Operators
        if (isOperatorChar(c)) {
            int startLine = line;
            int startCol = column;
            std::string lexeme;
            lexeme += c;
            i++;
            column++;

            // Check for multi-char operators
            if (i < code.length() && isOperatorChar(code[i])) {
                lexeme += code[i];
                i++;
                column++;
            }

            tokens.push_back(std::make_shared<Token>(TokenType::OPERATOR, lexeme, startLine, startCol));
            continue;
        }

        // Punctuation
        if (isPunctuation(c)) {
            tokens.push_back(std::make_shared<Token>(TokenType::PUNCTUATION, std::string(1, c), line, column));
            i++;
            column++;
            continue;
        }

        // Unknown
        tokens.push_back(std::make_shared<Token>(TokenType::UNKNOWN, std::string(1, c), line, column));
        i++;
        column++;
    }

    return tokens;
}

void Tokeniser::setLanguage(Language lang) {
    language = lang;
    initKeywords();
}

Language Tokeniser::getLanguage() const {
    return language;
}

std::string Tokeniser::getLanguageName() const {
    switch (language) {
        case Language::PYTHON:      return "Python";
        case Language::JAVA:        return "Java";
        case Language::CPP:         return "C++";
        case Language::JAVASCRIPT:  return "JavaScript";
        case Language::CSHARP:      return "C#";
        default:                    return "Unknown";
    }
}
