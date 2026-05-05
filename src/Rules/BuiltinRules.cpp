#include "BuiltinRules.hpp"
#include "../Analyser/StaticAnalyser.hpp"
#include "../Rule/Rule.hpp"
#include "../source/SourceFile.hpp"
#include <algorithm>
#include <cctype>
#include <memory>
#include <ostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

std::vector<std::string_view> splitLines(const std::string& content) {
    std::vector<std::string_view> lines;
    std::string_view sv(content);
    size_t pos = 0;
    while (pos <= sv.size()) {
        size_t nl = sv.find('\n', pos);
        if (nl == std::string_view::npos) {
            nl = sv.size();
        }
        lines.push_back(sv.substr(pos, nl - pos));
        pos = nl + 1;
    }
    return lines;
}

class LineLengthRule : public Rule {
    int maxLen_;
public:
    explicit LineLengthRule(int maxLen = 120)
        : Rule("line-length", "Line Too Long",
               "Lines should not exceed " + std::to_string(maxLen) + " characters",
               "STYLE", SeverityLevel::WARNING, ViolationType::STYLE, LanguageType::CPP),
          maxLen_(maxLen) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>&,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        auto lines = splitLines(sourceFile->getContent());
        for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
            const int len = static_cast<int>(lines[i].size());
            if (len > maxLen_) {
                violations.push_back(std::make_shared<Violation>(
                    "line-length-" + std::to_string(i + 1),
                    shared_from_this(), sourceFile,
                    i + 1, 1,
                    "Line length " + std::to_string(len) +
                    " exceeds limit of " + std::to_string(maxLen_),
                    SeverityLevel::WARNING));
            }
        }
        return violations;
    }
};

class TrailingWhitespaceRule : public Rule {
public:
    TrailingWhitespaceRule()
        : Rule("trailing-ws", "Trailing Whitespace",
               "Lines must not have trailing spaces or tabs",
               "STYLE", SeverityLevel::INFO, ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>&,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        auto lines = splitLines(sourceFile->getContent());
        for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
            const auto& line = lines[i];
            if (!line.empty() && (line.back() == ' ' || line.back() == '\t')) {
                violations.push_back(std::make_shared<Violation>(
                    "trailing-ws-" + std::to_string(i + 1),
                    shared_from_this(), sourceFile,
                    i + 1, static_cast<int>(line.size()),
                    "Trailing whitespace detected",
                    SeverityLevel::INFO));
            }
        }
        return violations;
    }
};

class TabIndentationRule : public Rule {
public:
    TabIndentationRule()
        : Rule("tab-indent", "Tab Indentation",
               "Use spaces for indentation, not tabs",
               "STYLE", SeverityLevel::WARNING, ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>&,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        auto lines = splitLines(sourceFile->getContent());
        for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
            if (!lines[i].empty() && lines[i][0] == '\t') {
                violations.push_back(std::make_shared<Violation>(
                    "tab-indent-" + std::to_string(i + 1),
                    shared_from_this(), sourceFile,
                    i + 1, 1,
                    "Line starts with a tab — use spaces for indentation",
                    SeverityLevel::WARNING));
                break;
            }
        }
        return violations;
    }
};

class MagicNumberRule : public Rule {
    static const std::unordered_set<std::string> kAllowed;
public:
    MagicNumberRule()
        : Rule("magic-number", "Magic Number",
               "Numeric literals other than 0/1 should be named constants",
               "STYLE", SeverityLevel::INFO, ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        std::unordered_set<std::string> reported;
        for (const auto& tok : tokens) {
            if (tok->getType() == TokenType::NUMBER) {
                const std::string& v = tok->getLexeme();
                if (kAllowed.count(v) == 0 && reported.insert(v).second) {
                    violations.push_back(std::make_shared<Violation>(
                        "magic-num-" + v,
                        shared_from_this(), sourceFile,
                        tok->getLine(), tok->getColumn(),
                        "Magic number " + v + " — consider a named constant",
                        SeverityLevel::INFO));
                }
            }
        }
        return violations;
    }
};

const std::unordered_set<std::string> MagicNumberRule::kAllowed = {"0", "1", "-1"};

class NamingConventionRule : public Rule {
public:
    NamingConventionRule()
        : Rule("naming", "Naming Convention",
               "Prefer kConstName or constexpr over SCREAMING_SNAKE_CASE",
               "STYLE", SeverityLevel::INFO, ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        std::unordered_set<std::string> reported;
        for (size_t i = 0; i < tokens.size(); ++i) {
            const auto& tok = tokens[i];
            if (tok->getType() != TokenType::IDENTIFIER) {
                continue;
            }
            const std::string& name = tok->getLexeme();
            if (name.size() < 3 || !std::isupper(static_cast<unsigned char>(name[0]))) {
                continue;
            }
            if (i > 0) {
                const std::string& prev = tokens[i - 1]->getLexeme();
                if (prev == "class" || prev == "struct" || prev == "enum" ||
                    prev == "namespace" || prev == "using" || prev == "typedef") {
                    continue;
                }
            }
            const bool allCaps = std::all_of(name.begin(), name.end(), [](char c) {
                return std::isupper(static_cast<unsigned char>(c)) ||
                       c == '_' || std::isdigit(static_cast<unsigned char>(c));
            });
            if (allCaps && name.size() > 4 && reported.insert(name).second) {
                violations.push_back(std::make_shared<Violation>(
                    "naming-" + name,
                    shared_from_this(), sourceFile,
                    tok->getLine(), tok->getColumn(),
                    "SCREAMING_SNAKE_CASE identifier '" + name +
                    "' — prefer kConstName or constexpr",
                    SeverityLevel::INFO));
            }
        }
        return violations;
    }
};

class NullptrRule : public Rule {
public:
    NullptrRule()
        : Rule("use-nullptr", "Use nullptr Instead of NULL",
               "Prefer nullptr over NULL for type safety",
               "STYLE", SeverityLevel::WARNING, ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        for (const auto& tok : tokens) {
            if (tok->getLexeme() == "NULL") {
                violations.push_back(std::make_shared<Violation>(
                    "null-" + std::to_string(tok->getLine()),
                    shared_from_this(), sourceFile,
                    tok->getLine(), tok->getColumn(),
                    "Use nullptr instead of NULL",
                    SeverityLevel::WARNING));
            }
        }
        return violations;
    }
};

class CCastRule : public Rule {
public:
    CCastRule()
        : Rule("c-style-cast", "C-Style Cast",
               "Use static_cast / reinterpret_cast instead of C-style casts",
               "STYLE", SeverityLevel::WARNING, ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        static const std::unordered_set<std::string> kTypes = {
            "int", "long", "float", "double", "char", "short", "unsigned", "void",
            "size_t", "uint8_t", "uint16_t", "uint32_t", "uint64_t",
            "int8_t", "int16_t", "int32_t", "int64_t"
        };
        std::vector<std::shared_ptr<Violation>> violations;
        for (size_t i = 0; i + 3 < tokens.size(); ++i) {
            if (tokens[i]->getLexeme() != "(") {
                continue;
            }
            if (!kTypes.count(tokens[i + 1]->getLexeme())) {
                continue;
            }
            if (tokens[i + 2]->getLexeme() != ")") {
                continue;
            }
            if (tokens[i + 3]->getType() == TokenType::IDENTIFIER) {
                violations.push_back(std::make_shared<Violation>(
                    "ccast-" + std::to_string(tokens[i]->getLine()),
                    shared_from_this(), sourceFile,
                    tokens[i]->getLine(), tokens[i]->getColumn(),
                    "C-style cast to '" + tokens[i + 1]->getLexeme() +
                    "' — use static_cast<" + tokens[i + 1]->getLexeme() + ">(...)",
                    SeverityLevel::WARNING));
            }
        }
        return violations;
    }
};

class ConstRefRule : public Rule {
public:
    ConstRefRule()
        : Rule("const-ref", "Missing const on Reference Parameter",
               "Non-modified reference parameters should be const",
               "STYLE", SeverityLevel::INFO, ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        for (size_t i = 1; i + 1 < tokens.size(); ++i) {
            if (tokens[i]->getLexeme() != "&") {
                continue;
            }
            if (tokens[i + 1]->getType() != TokenType::IDENTIFIER) {
                continue;
            }
            if (tokens[i - 1]->getType() != TokenType::IDENTIFIER &&
                tokens[i - 1]->getType() != TokenType::KEYWORD) {
                continue;
            }
            const bool hasConst = (i >= 2 && tokens[i - 2]->getLexeme() == "const") ||
                                  (tokens[i - 1]->getLexeme() == "const");
            if (hasConst) {
                continue;
            }
            violations.push_back(std::make_shared<Violation>(
                "const-ref-" + std::to_string(tokens[i]->getLine()),
                shared_from_this(), sourceFile,
                tokens[i]->getLine(), tokens[i]->getColumn(),
                "Reference parameter '" + tokens[i + 1]->getLexeme() +
                "' may be missing const",
                SeverityLevel::INFO));
        }
        return violations;
    }
};

class HeaderGuardRule : public Rule {
public:
    HeaderGuardRule()
        : Rule("header-guard", "Missing Header Guard",
               "Header files must have #pragma once or an #ifndef guard",
               "STYLE", SeverityLevel::ERROR, ViolationType::STYLE, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        const std::string& path = sourceFile->getPath();
        const bool isHeader = (path.size() >= 2 && path.substr(path.size() - 2) == ".h") ||
                              (path.size() >= 4 && path.substr(path.size() - 4) == ".hpp");
        if (!isHeader) {
            return violations;
        }

        bool found = false;
        for (size_t i = 0; i < std::min(tokens.size(), size_t{20}); ++i) {
            const std::string& lex = tokens[i]->getLexeme();
            if (lex == "pragma" || lex == "once" || lex == "ifndef" || lex == "if") {
                found = true;
                break;
            }
        }
        if (!found) {
            violations.push_back(std::make_shared<Violation>(
                "header-guard",
                shared_from_this(), sourceFile, 1, 1,
                "Header file missing #pragma once or #ifndef guard",
                SeverityLevel::ERROR));
        }
        return violations;
    }
};

class FunctionComplexityRule : public Rule {
    int warnAt_;
    int errorAt_;
public:
    explicit FunctionComplexityRule(int warn = 10, int error = 20)
        : Rule("func-complexity", "High Cyclomatic Complexity",
               "Functions should not have excessive cyclomatic complexity",
               "COMPLEXITY", SeverityLevel::WARNING, ViolationType::COMPLEXITY, LanguageType::CPP),
          warnAt_(warn), errorAt_(error) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        static const std::unordered_set<std::string> kBranch = {
            "if", "else", "for", "while", "do", "case", "catch", "&&", "||", "?", "switch"
        };
        int complexity = 1;
        for (const auto& tok : tokens) {
            if (kBranch.count(tok->getLexeme())) {
                ++complexity;
            }
        }

        std::vector<std::shared_ptr<Violation>> violations;
        if (complexity > warnAt_) {
            const SeverityLevel sev =
                (complexity > errorAt_) ? SeverityLevel::ERROR : SeverityLevel::WARNING;
            violations.push_back(std::make_shared<Violation>(
                "cyclomatic-" + std::to_string(complexity),
                shared_from_this(), sourceFile, 1, 1,
                "Cyclomatic complexity is " + std::to_string(complexity) +
                " (warn=" + std::to_string(warnAt_) +
                ", error=" + std::to_string(errorAt_) + ")",
                sev));
        }
        return violations;
    }
};

class DeepNestingRule : public Rule {
    int maxDepth_;
public:
    explicit DeepNestingRule(int maxDepth = 4)
        : Rule("deep-nesting", "Deep Nesting",
               "Code should not nest deeper than " + std::to_string(maxDepth) + " levels",
               "COMPLEXITY", SeverityLevel::WARNING, ViolationType::COMPLEXITY, LanguageType::CPP),
          maxDepth_(maxDepth) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        int depth = 0;
        int maxSeen = 0;
        int violLine = 1;
        for (const auto& tok : tokens) {
            if (tok->getLexeme() == "{") {
                if (++depth > maxSeen) {
                    maxSeen = depth;
                    violLine = tok->getLine();
                }
            } else if (tok->getLexeme() == "}") {
                if (depth > 0) {
                    --depth;
                }
            }
        }
        if (maxSeen > maxDepth_) {
            violations.push_back(std::make_shared<Violation>(
                "nesting-" + std::to_string(maxSeen),
                shared_from_this(), sourceFile, violLine, 1,
                "Maximum nesting depth " + std::to_string(maxSeen) +
                " exceeds limit of " + std::to_string(maxDepth_),
                SeverityLevel::WARNING));
        }
        return violations;
    }
};

class LargeFileRule : public Rule {
    int warnLines_;
    int errorLines_;
public:
    explicit LargeFileRule(int warn = 400, int error = 800)
        : Rule("large-file", "Large File",
               "Files should not exceed " + std::to_string(warn) + " lines",
               "COMPLEXITY", SeverityLevel::WARNING, ViolationType::COMPLEXITY, LanguageType::CPP),
          warnLines_(warn), errorLines_(error) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>&,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        const std::string& c = sourceFile->getContent();
        const int lines = static_cast<int>(std::count(c.begin(), c.end(), '\n')) + 1;
        if (lines > warnLines_) {
            const SeverityLevel sev =
                (lines > errorLines_) ? SeverityLevel::ERROR : SeverityLevel::WARNING;
            violations.push_back(std::make_shared<Violation>(
                "large-file-" + std::to_string(lines),
                shared_from_this(), sourceFile, 1, 1,
                "File has " + std::to_string(lines) + " lines (warn=" +
                std::to_string(warnLines_) + ", error=" + std::to_string(errorLines_) + ")",
                sev));
        }
        return violations;
    }
};

class LongParameterListRule : public Rule {
    int maxParams_;
public:
    explicit LongParameterListRule(int maxParams = 5)
        : Rule("long-param-list", "Long Parameter List",
               "Functions should have at most " + std::to_string(maxParams) + " parameters",
               "COMPLEXITY", SeverityLevel::WARNING, ViolationType::COMPLEXITY, LanguageType::CPP),
          maxParams_(maxParams) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        for (size_t i = 1; i < tokens.size(); ++i) {
            if (tokens[i]->getLexeme() != "(") {
                continue;
            }
            if (tokens[i - 1]->getType() != TokenType::IDENTIFIER) {
                continue;
            }
            int depth = 1;
            int commas = 0;
            size_t j = i + 1;
            while (j < tokens.size() && depth > 0) {
                const std::string& lex = tokens[j]->getLexeme();
                if (lex == "(") {
                    ++depth;
                } else if (lex == ")") {
                    --depth;
                } else if (lex == "," && depth == 1) {
                    ++commas;
                }
                ++j;
            }
            const int params = (commas > 0 || j > i + 2) ? commas + 1 : 0;
            if (params > maxParams_) {
                violations.push_back(std::make_shared<Violation>(
                    "param-list-" + std::to_string(tokens[i]->getLine()),
                    shared_from_this(), sourceFile,
                    tokens[i]->getLine(), tokens[i]->getColumn(),
                    "'" + tokens[i - 1]->getLexeme() + "' has " +
                    std::to_string(params) + " parameters (max " +
                    std::to_string(maxParams_) + ")",
                    SeverityLevel::WARNING));
            }
        }
        return violations;
    }
};

class EmptyCatchRule : public Rule {
public:
    EmptyCatchRule()
        : Rule("empty-catch", "Empty Catch Block",
               "Catch blocks must not silently swallow exceptions",
               "COMPLEXITY", SeverityLevel::WARNING, ViolationType::COMPLEXITY, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        for (size_t i = 0; i + 3 < tokens.size(); ++i) {
            if (tokens[i]->getLexeme() != "catch") {
                continue;
            }
            size_t j = i + 1;
            int depth = 0;
            while (j < tokens.size()) {
                if (tokens[j]->getLexeme() == "(") {
                    ++depth;
                    ++j;
                } else if (tokens[j]->getLexeme() == ")") {
                    --depth;
                    ++j;
                    if (depth == 0) {
                        break;
                    }
                } else {
                    ++j;
                }
            }
            if (j < tokens.size() && tokens[j]->getLexeme() == "{" &&
                j + 1 < tokens.size() && tokens[j + 1]->getLexeme() == "}") {
                violations.push_back(std::make_shared<Violation>(
                    "empty-catch-" + std::to_string(tokens[i]->getLine()),
                    shared_from_this(), sourceFile,
                    tokens[i]->getLine(), tokens[i]->getColumn(),
                    "Empty catch block — exception is silently swallowed",
                    SeverityLevel::WARNING));
            }
        }
        return violations;
    }
};

class GlobalVariableRule : public Rule {
public:
    GlobalVariableRule()
        : Rule("global-var", "Global Variable",
               "Avoid non-const global variables — they create hidden coupling",
               "COMPLEXITY", SeverityLevel::WARNING, ViolationType::COMPLEXITY, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        static const std::unordered_set<std::string> kTypes = {
            "int", "long", "float", "double", "char", "bool",
            "uint8_t", "uint32_t", "uint64_t", "size_t"
        };
        std::vector<std::shared_ptr<Violation>> violations;
        int depth = 0;
        for (size_t i = 0; i < tokens.size(); ++i) {
            const std::string& lex = tokens[i]->getLexeme();
            if (lex == "{") {
                ++depth;
                continue;
            }
            if (lex == "}") {
                if (depth > 0) {
                    --depth;
                }
                continue;
            }
            if (depth != 0 || !kTypes.count(lex)) {
                continue;
            }
            const bool hasConst = (i > 0 && tokens[i - 1]->getLexeme() == "const") ||
                                  (i > 1 && tokens[i - 2]->getLexeme() == "const");
            if (hasConst) {
                continue;
            }
            if (i > 0 && tokens[i - 1]->getLexeme() == "return") {
                continue;
            }
            if (i + 1 < tokens.size() && tokens[i + 1]->getType() == TokenType::IDENTIFIER) {
                violations.push_back(std::make_shared<Violation>(
                    "global-var-" + std::to_string(tokens[i]->getLine()),
                    shared_from_this(), sourceFile,
                    tokens[i]->getLine(), tokens[i]->getColumn(),
                    "Global variable '" + tokens[i + 1]->getLexeme() +
                    "' — use const, static, or move into a class",
                    SeverityLevel::WARNING));
            }
        }
        return violations;
    }
};

class RawPointerRule : public Rule {
public:
    RawPointerRule()
        : Rule("raw-ptr", "Raw Pointer",
               "Prefer unique_ptr / shared_ptr over raw owning pointers",
               "COMPLEXITY", SeverityLevel::INFO, ViolationType::COMPLEXITY, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        for (size_t i = 1; i + 1 < tokens.size(); ++i) {
            if (tokens[i]->getLexeme() != "*") {
                continue;
            }
            const auto& prev = tokens[i - 1];
            if (prev->getType() != TokenType::IDENTIFIER &&
                prev->getType() != TokenType::KEYWORD) {
                continue;
            }
            if (tokens[i + 1]->getType() != TokenType::IDENTIFIER) {
                continue;
            }
            if (i + 2 < tokens.size() && tokens[i + 2]->getLexeme() == "(") {
                continue;
            }
            violations.push_back(std::make_shared<Violation>(
                "rawptr-" + std::to_string(tokens[i]->getLine()),
                shared_from_this(), sourceFile,
                tokens[i]->getLine(), tokens[i]->getColumn(),
                "Raw pointer '" + tokens[i + 1]->getLexeme() +
                "' — consider std::unique_ptr or std::shared_ptr",
                SeverityLevel::INFO));
        }
        return violations;
    }
};

class UnsafeFunctionRule : public Rule {
    static const std::unordered_map<std::string, std::string> kUnsafe;
public:
    UnsafeFunctionRule()
        : Rule("unsafe-func", "Unsafe C-Library Function",
               "Detect buffer-overflow-prone C-library functions",
               "SECURITY", SeverityLevel::ERROR, ViolationType::SECURITY, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        std::unordered_set<std::string> reported;
        for (const auto& tok : tokens) {
            if (tok->getType() != TokenType::IDENTIFIER) {
                continue;
            }
            const auto it = kUnsafe.find(tok->getLexeme());
            if (it != kUnsafe.end() && reported.insert(it->first).second) {
                violations.push_back(std::make_shared<Violation>(
                    "unsafe-func-" + it->first,
                    shared_from_this(), sourceFile,
                    tok->getLine(), tok->getColumn(),
                    "Unsafe function '" + it->first + "' — " + it->second,
                    SeverityLevel::ERROR));
            }
        }
        return violations;
    }
};

const std::unordered_map<std::string, std::string> UnsafeFunctionRule::kUnsafe = {
    {"strcpy", "use strncpy or std::string assignment"},
    {"strcat", "use strncat or std::string::append"},
    {"gets", "use fgets or std::getline — no bounds checking"},
    {"sprintf", "use snprintf with an explicit size"},
    {"scanf", "use fgets+sscanf or std::cin with width specifiers"},
    {"vsprintf", "use vsnprintf with an explicit size"},
    {"tmpnam", "use mkstemp for atomic temp-file creation"},
    {"rand", "use <random> (std::mt19937) for quality randomness"},
};

class HardcodedCredentialRule : public Rule {
public:
    HardcodedCredentialRule()
        : Rule("hardcoded-cred", "Hardcoded Credential",
               "Passwords and tokens must not appear as string literals",
               "SECURITY", SeverityLevel::ERROR, ViolationType::SECURITY, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        static const std::vector<std::string> kKeywords = {
            "password", "passwd", "secret", "apikey", "api_key", "token", "private_key"
        };
        std::vector<std::shared_ptr<Violation>> violations;
        for (size_t i = 0; i + 2 < tokens.size(); ++i) {
            if (tokens[i]->getType() != TokenType::IDENTIFIER) {
                continue;
            }
            std::string lower = tokens[i]->getLexeme();
            std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            });
            const bool matched = std::any_of(kKeywords.begin(), kKeywords.end(),
                [&](const std::string& kw) { return lower.find(kw) != std::string::npos; });
            if (!matched || tokens[i + 1]->getLexeme() != "=") {
                continue;
            }
            if (tokens[i + 2]->getType() == TokenType::STRING) {
                violations.push_back(std::make_shared<Violation>(
                    "hardcred-" + std::to_string(tokens[i]->getLine()),
                    shared_from_this(), sourceFile,
                    tokens[i]->getLine(), tokens[i]->getColumn(),
                    "Possible hardcoded credential in '" + tokens[i]->getLexeme() + "'",
                    SeverityLevel::ERROR));
            }
        }
        return violations;
    }
};

class IntegerNarrowingRule : public Rule {
public:
    IntegerNarrowingRule()
        : Rule("int-narrowing", "Integer Narrowing Risk",
               "Assigning a 64-bit value to int may silently truncate",
               "SECURITY", SeverityLevel::WARNING, ViolationType::SECURITY, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        static const std::unordered_set<std::string> kWideHints = {
            "size", "length", "strlen", "size_t", "uint64_t", "int64_t", "ptrdiff_t", "long"
        };
        std::vector<std::shared_ptr<Violation>> violations;
        for (size_t i = 0; i + 3 < tokens.size(); ++i) {
            if (tokens[i]->getLexeme() != "int") {
                continue;
            }
            if (tokens[i + 1]->getType() != TokenType::IDENTIFIER) {
                continue;
            }
            if (tokens[i + 2]->getLexeme() != "=") {
                continue;
            }
            for (size_t j = i + 3; j < std::min(tokens.size(), i + 12); ++j) {
                if (tokens[j]->getLexeme() == ";") {
                    break;
                }
                if (kWideHints.count(tokens[j]->getLexeme())) {
                    violations.push_back(std::make_shared<Violation>(
                        "int-narrow-" + std::to_string(tokens[i]->getLine()),
                        shared_from_this(), sourceFile,
                        tokens[i]->getLine(), tokens[i]->getColumn(),
                        "int '" + tokens[i + 1]->getLexeme() +
                        "' assigned from potentially 64-bit source — use size_t or check range",
                        SeverityLevel::WARNING));
                    break;
                }
            }
        }
        return violations;
    }
};

class IgnoredReturnValueRule : public Rule {
    static const std::unordered_set<std::string> kMustCheck;
public:
    IgnoredReturnValueRule()
        : Rule("ignored-retval", "Ignored Return Value",
               "Return values of error-signalling functions must not be discarded",
               "SECURITY", SeverityLevel::WARNING, ViolationType::SECURITY, LanguageType::CPP) {}

    std::vector<std::shared_ptr<Violation>> evaluate(
        const std::shared_ptr<ASTNode>&,
        const std::vector<std::shared_ptr<Token>>& tokens,
        const std::shared_ptr<SourceFile>& sourceFile) override
    {
        std::vector<std::shared_ptr<Violation>> violations;
        for (size_t i = 1; i < tokens.size(); ++i) {
            if (!kMustCheck.count(tokens[i]->getLexeme())) {
                continue;
            }
            if (i + 1 >= tokens.size() || tokens[i + 1]->getLexeme() != "(") {
                continue;
            }
            const std::string& prev = tokens[i - 1]->getLexeme();
            if (prev == ";" || prev == "{" || prev == "}") {
                violations.push_back(std::make_shared<Violation>(
                    "ignored-ret-" + tokens[i]->getLexeme() +
                    "-" + std::to_string(tokens[i]->getLine()),
                    shared_from_this(), sourceFile,
                    tokens[i]->getLine(), tokens[i]->getColumn(),
                    "Return value of '" + tokens[i]->getLexeme() + "' is discarded",
                    SeverityLevel::WARNING));
            }
        }
        return violations;
    }
};

const std::unordered_set<std::string> IgnoredReturnValueRule::kMustCheck = {
    "fopen", "fread", "fwrite", "fclose", "malloc", "realloc",
    "pthread_create", "pthread_mutex_lock", "pthread_mutex_unlock",
    "read", "write", "send", "recv", "connect", "bind", "listen",
    "remove", "rename", "system", "chdir",
};

}  // namespace

void registerBuiltinRules(
    const std::shared_ptr<StaticAnalyser>& analyser,
    int maxLineLen,
    std::ostream& out)
{
    out << "\nRegistering rules:\n";

    analyser->registerRule(std::make_shared<LineLengthRule>(maxLineLen));
    out << "  [STYLE]      line-length      – lines <= " << maxLineLen << " chars\n";
    analyser->registerRule(std::make_shared<TrailingWhitespaceRule>());
    out << "  [STYLE]      trailing-ws      – no trailing whitespace\n";
    analyser->registerRule(std::make_shared<TabIndentationRule>());
    out << "  [STYLE]      tab-indent       – spaces, not tabs\n";
    analyser->registerRule(std::make_shared<MagicNumberRule>());
    out << "  [STYLE]      magic-number     – named constants over literals\n";
    analyser->registerRule(std::make_shared<NamingConventionRule>());
    out << "  [STYLE]      naming           – no SCREAMING_SNAKE_CASE\n";
    analyser->registerRule(std::make_shared<NullptrRule>());
    out << "  [STYLE]      use-nullptr      – nullptr not NULL\n";
    analyser->registerRule(std::make_shared<CCastRule>());
    out << "  [STYLE]      c-style-cast     – use static_cast\n";
    analyser->registerRule(std::make_shared<ConstRefRule>());
    out << "  [STYLE]      const-ref        – const on ref params\n";
    analyser->registerRule(std::make_shared<HeaderGuardRule>());
    out << "  [STYLE]      header-guard     – #pragma once / #ifndef\n";

    analyser->registerRule(std::make_shared<FunctionComplexityRule>());
    out << "  [COMPLEXITY] func-complexity  – cyclomatic > 10 (error > 20)\n";
    analyser->registerRule(std::make_shared<DeepNestingRule>());
    out << "  [COMPLEXITY] deep-nesting     – brace depth > 4\n";
    analyser->registerRule(std::make_shared<LargeFileRule>());
    out << "  [COMPLEXITY] large-file       – > 400 lines (error > 800)\n";
    analyser->registerRule(std::make_shared<LongParameterListRule>());
    out << "  [COMPLEXITY] long-param-list  – > 5 parameters\n";
    analyser->registerRule(std::make_shared<EmptyCatchRule>());
    out << "  [COMPLEXITY] empty-catch      – swallowed exceptions\n";
    analyser->registerRule(std::make_shared<GlobalVariableRule>());
    out << "  [COMPLEXITY] global-var       – non-const globals\n";
    analyser->registerRule(std::make_shared<RawPointerRule>());
    out << "  [COMPLEXITY] raw-ptr          – prefer smart pointers\n";

    analyser->registerRule(std::make_shared<UnsafeFunctionRule>());
    out << "  [SECURITY]   unsafe-func    - strcpy/gets/sprintf/etc.\n";
    analyser->registerRule(std::make_shared<HardcodedCredentialRule>());
    out << "  [SECURITY]   hardcoded-cred - passwords in literals\n";
    analyser->registerRule(std::make_shared<IntegerNarrowingRule>());
    out << "  [SECURITY]   int-narrowing  - 64-bit -> int truncation\n";
    analyser->registerRule(std::make_shared<IgnoredReturnValueRule>());
    out << "  [SECURITY]   ignored-retval  - discarded fopen/malloc/etc.\n";
}
