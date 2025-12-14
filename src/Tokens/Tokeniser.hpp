#ifndef TOKENISER_HPP
#define TOKENISER_HPP

#include <string>
#include <vector>
#include <memory>
#include <map>
#include "Token.hpp"
#include "../source/SourceFile.hpp"

enum class Language {
    PYTHON,
    JAVA,
    CPP,
    JAVASCRIPT,
    CSHARP,
    UNKNOWN
};

class Tokeniser {
private:
    Language language;
    std::map<std::string, TokenType> keywordMap;
    
    // Helper methods for tokenization
    void initKeywords();
    TokenType identifyKeywordOrIdentifier(const std::string& lexeme);
    bool isKeyword(const std::string& word) const;
    bool isDigit(char c) const;
    bool isAlpha(char c) const;
    bool isAlphaNumeric(char c) const;
    bool isOperatorChar(char c) const;
    bool isPunctuation(char c) const;

public:
    explicit Tokeniser(Language lang = Language::CPP);
    ~Tokeniser();

    // Main tokenization
    std::vector<std::shared_ptr<Token>> tokenize(const std::shared_ptr<SourceFile>& file);
    std::vector<std::shared_ptr<Token>> tokenizeString(const std::string& code);

    // Tokenizer configuration
    void setLanguage(Language lang);
    Language getLanguage() const;

    // Utility
    std::string getLanguageName() const;
};

#endif // TOKENISER_HPP
