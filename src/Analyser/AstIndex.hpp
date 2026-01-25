#ifndef ASTINDEX_HPP
#define ASTINDEX_HPP

#include <map>
#include <memory>
#include <vector>
#include "../AST/ASTNode.hpp"

class AstIndex {
private:
    std::shared_ptr<ASTNode> root;
    std::map<NodeType, std::vector<std::shared_ptr<ASTNode>>> nodesByType;
    int totalNodeCount;
    int maxDepth;

    void build(const std::shared_ptr<ASTNode>& node, int depth);
    static const std::vector<std::shared_ptr<ASTNode>>& emptyNodes();

public:
    AstIndex();
    explicit AstIndex(const std::shared_ptr<ASTNode>& astRoot);

    void rebuild(const std::shared_ptr<ASTNode>& astRoot);
    bool hasRoot() const;
    std::shared_ptr<ASTNode> getRoot() const;

    int getTotalNodeCount() const;
    int getMaxDepth() const;

    const std::vector<std::shared_ptr<ASTNode>>& getNodesByType(NodeType type) const;
    int getNodeCount(NodeType type) const;
};

#endif // ASTINDEX_HPP
