#ifndef TOKENISER_HPP
#define TOKENISER_HPP

/**
 * Tokenizer interface for language-specific lexical analysis.
 */

#include <string>
#include <vector>
#include <memory>
#include <map>
#include "Token.hpp"
#include "../source/SourceFile.hpp"

/**
 * Supported tokenizer language modes.
 */
enum class Language {
    PYTHON,
    JAVA,
    CPP,
    JAVASCRIPT,
    CSHARP,
    UNKNOWN
};

/**
 * Converts source content into tokens.
 */
class Tokeniser {
private:
    Language language;
    std::map<std::string, TokenType> keywordMap;

    void initKeywords();
    TokenType identifyKeywordOrIdentifier(const std::string& lexeme);
    bool isKeyword(const std::string& word) const;
    bool isDigit(char c) const;
    bool isAlpha(char c) const;
    bool isAlphaNumeric(char c) const;
    bool isOperatorChar(char c) const;
    bool isPunctuation(char c) const;

public:
    /**
     * Construct tokenizer.
     * @param lang Language mode.
     */
    explicit Tokeniser(Language lang = Language::CPP);

    /**
     * Destroy tokenizer.
     */
    ~Tokeniser();

    /**
     * Tokenize source file.
     * @param file Source file.
     * @return Token list.
     */
    std::vector<std::shared_ptr<Token>> tokenize(const std::shared_ptr<SourceFile>& file);

    /**
     * Tokenize raw code string.
     * @param code Source content.
     * @return Token list.
     */
    std::vector<std::shared_ptr<Token>> tokenizeString(const std::string& code);

    /**
     * Set tokenizer language mode.
     * @param lang Language mode.
     */
    void setLanguage(Language lang);

    /**
     * Get tokenizer language mode.
     * @return Language enum.
     */
    Language getLanguage() const;

    /**
     * Get human-readable language label.
     * @return Language name.
     */
    std::string getLanguageName() const;
};

#endif
