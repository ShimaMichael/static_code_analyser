#ifndef ANALYSISCONTEXT_HPP
#define ANALYSISCONTEXT_HPP

#include <memory>
#include <vector>
#include "../source/SourceFile.hpp"
#include "../AST/ASTNode.hpp"
#include "../Tokens/Token.hpp"
#include "AstIndex.hpp"

class AnalysisContext {
private:
    std::shared_ptr<SourceFile> sourceFile;
    std::shared_ptr<ASTNode> astRoot;
    AstIndex astIndex;
    std::vector<std::shared_ptr<Token>> legacyTokens;

public:
    AnalysisContext(
        const std::shared_ptr<SourceFile>& file,
        const std::shared_ptr<ASTNode>& ast,
        const std::vector<std::shared_ptr<Token>>& tokens = {});

    std::shared_ptr<SourceFile> getSourceFile() const;
    std::shared_ptr<ASTNode> getAst() const;
    const AstIndex& getAstIndex() const;

    // Compatibility only. New rules should rely on AST/AstIndex.
    const std::vector<std::shared_ptr<Token>>& getLegacyTokens() const;
};

#endif // ANALYSISCONTEXT_HPP
