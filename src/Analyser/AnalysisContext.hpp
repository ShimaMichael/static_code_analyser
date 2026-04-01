#ifndef ANALYSISCONTEXT_HPP
#define ANALYSISCONTEXT_HPP

/**
 * Shared per-file analysis context passed to rules.
 */

#include <memory>
#include <vector>
#include "../source/SourceFile.hpp"
#include "../AST/ASTNode.hpp"
#include "../Tokens/Token.hpp"
#include "AstIndex.hpp"

/**
 * Provides immutable inputs needed for rule execution.
 */
class AnalysisContext {
private:
    std::shared_ptr<SourceFile> sourceFile;
    std::shared_ptr<ASTNode> astRoot;
    AstIndex astIndex;
    std::vector<std::shared_ptr<Token>> legacyTokens;

public:
    /**
     * Construct analysis context for one file.
     * @param file Source file object.
     * @param ast Parsed AST root.
     * @param tokens Legacy token stream for compatibility rules.
     */
    AnalysisContext(
        const std::shared_ptr<SourceFile>& file,
        const std::shared_ptr<ASTNode>& ast,
        const std::vector<std::shared_ptr<Token>>& tokens = {});

    /**
     * Get source file.
     * @return Source file pointer.
     */
    std::shared_ptr<SourceFile> getSourceFile() const;

    /**
     * Get AST root.
     * @return AST root pointer.
     */
    std::shared_ptr<ASTNode> getAst() const;

    /**
     * Get AST index.
     * @return Indexed AST view.
     */
    const AstIndex& getAstIndex() const;

    /**
     * Get legacy token stream.
     * @return Token list for compatibility rules.
     */
    const std::vector<std::shared_ptr<Token>>& getLegacyTokens() const;
};

#endif
