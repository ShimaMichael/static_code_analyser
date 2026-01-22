#include "AnalysisContext.hpp"

AnalysisContext::AnalysisContext(
    const std::shared_ptr<SourceFile>& file,
    const std::shared_ptr<ASTNode>& ast,
    const std::vector<std::shared_ptr<Token>>& tokens)
    : sourceFile(file), astRoot(ast), astIndex(ast), legacyTokens(tokens) {}

std::shared_ptr<SourceFile> AnalysisContext::getSourceFile() const {
    return sourceFile;
}

std::shared_ptr<ASTNode> AnalysisContext::getAst() const {
    return astRoot;
}

const AstIndex& AnalysisContext::getAstIndex() const {
    return astIndex;
}

const std::vector<std::shared_ptr<Token>>& AnalysisContext::getLegacyTokens() const {
    return legacyTokens;
}
