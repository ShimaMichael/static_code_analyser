#ifndef ASTINDEX_HPP
#define ASTINDEX_HPP

/**
 * Lightweight index over AST nodes for fast type-based queries.
 */

#include <map>
#include <memory>
#include <vector>
#include "../AST/ASTNode.hpp"

/**
 * Precomputes node buckets and simple tree statistics.
 */
class AstIndex {
private:
    std::shared_ptr<ASTNode> root;
    std::map<NodeType, std::vector<std::shared_ptr<ASTNode>>> nodesByType;
    int totalNodeCount;
    int maxDepth;

    void build(const std::shared_ptr<ASTNode>& node, int depth);
    static const std::vector<std::shared_ptr<ASTNode>>& emptyNodes();

public:
    /**
     * Construct empty index.
     */
    AstIndex();

    /**
     * Construct and build index from AST root.
     * @param astRoot Root node.
     */
    explicit AstIndex(const std::shared_ptr<ASTNode>& astRoot);

    /**
     * Rebuild index for a new root.
     * @param astRoot Root node.
     */
    void rebuild(const std::shared_ptr<ASTNode>& astRoot);

    /**
     * Check if index has a root.
     * @return True when root is present.
     */
    bool hasRoot() const;

    /**
     * Get root node.
     * @return Root pointer.
     */
    std::shared_ptr<ASTNode> getRoot() const;

    /**
     * Get total node count.
     * @return Number of indexed nodes.
     */
    int getTotalNodeCount() const;

    /**
     * Get maximum tree depth.
     * @return Max depth value.
     */
    int getMaxDepth() const;

    /**
     * Get all nodes of a given type.
     * @param type Node type.
     * @return Immutable node list.
     */
    const std::vector<std::shared_ptr<ASTNode>>& getNodesByType(NodeType type) const;

    /**
     * Get count of nodes of a type.
     * @param type Node type.
     * @return Number of nodes.
     */
    int getNodeCount(NodeType type) const;
};

#endif
