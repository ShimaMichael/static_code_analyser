#include "AstIndex.hpp"
#include <algorithm>

AstIndex::AstIndex() : totalNodeCount(0), maxDepth(0) {}

AstIndex::AstIndex(const std::shared_ptr<ASTNode>& astRoot)
    : totalNodeCount(0), maxDepth(0) {
    rebuild(astRoot);
}

void AstIndex::rebuild(const std::shared_ptr<ASTNode>& astRoot) {
    root = astRoot;
    nodesByType.clear();
    totalNodeCount = 0;
    maxDepth = 0;

    if (!root) {
        return;
    }

    build(root, 0);
}

void AstIndex::build(const std::shared_ptr<ASTNode>& node, int depth) {
    if (!node) {
        return;
    }

    nodesByType[node->getType()].push_back(node);
    ++totalNodeCount;
    maxDepth = std::max(maxDepth, depth);

    for (const auto& child : node->getChildren()) {
        build(child, depth + 1);
    }
}

const std::vector<std::shared_ptr<ASTNode>>& AstIndex::emptyNodes() {
    static const std::vector<std::shared_ptr<ASTNode>> empty;
    return empty;
}

bool AstIndex::hasRoot() const {
    return root != nullptr;
}

std::shared_ptr<ASTNode> AstIndex::getRoot() const {
    return root;
}

int AstIndex::getTotalNodeCount() const {
    return totalNodeCount;
}

int AstIndex::getMaxDepth() const {
    return maxDepth;
}

const std::vector<std::shared_ptr<ASTNode>>& AstIndex::getNodesByType(NodeType type) const {
    auto it = nodesByType.find(type);
    if (it == nodesByType.end()) {
        return emptyNodes();
    }
    return it->second;
}

int AstIndex::getNodeCount(NodeType type) const {
    auto it = nodesByType.find(type);
    if (it == nodesByType.end()) {
        return 0;
    }
    return static_cast<int>(it->second.size());
}
