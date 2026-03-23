#ifndef ASTNODE_HPP
#define ASTNODE_HPP

/**
 * @file ASTNode.hpp
 * @brief AST node definitions for lightweight structural parsing.
 */

#include <string>
#include <vector>
#include <memory>

/** @brief Node categories used by the lightweight parser. */
enum class NodeType {
    PROGRAM,
    FUNCTION_DEF,
    CLASS_DEF,
    BLOCK,
    STATEMENT,
    EXPRESSION,
    DECLARATION,
    PARAMETER,
    UNKNOWN
};

/**
 * @class ASTNode
 * @brief Tree node used to represent parsed source structure.
 */
class ASTNode : public std::enable_shared_from_this<ASTNode> {
private:
    NodeType type;
    std::string name;
    int line;
    int column;
    std::string content;
    std::vector<std::shared_ptr<ASTNode>> children;
    std::shared_ptr<ASTNode> parent;

public:
    /** @brief Construct a node with location metadata. */
    ASTNode(NodeType type, const std::string& name, int line, int column);
    /** @brief Destroy the node. */
    ~ASTNode();

    /** @brief Get node type. */
    NodeType getType() const;
    /** @brief Get node name label. */
    std::string getName() const;
    /** @brief Get source line for this node. */
    int getLine() const;
    /** @brief Get source column for this node. */
    int getColumn() const;
    /** @brief Get free-form node content payload. */
    std::string getContent() const;
    /** @brief Get parent node, if any. */
    std::shared_ptr<ASTNode> getParent() const;
    /** @brief Get child nodes. */
    const std::vector<std::shared_ptr<ASTNode>>& getChildren() const;

    /** @brief Set node content payload. */
    void setContent(const std::string& content);
    /** @brief Set parent node reference. */
    void setParent(std::shared_ptr<ASTNode> parent);

    /** @brief Append a child node and set its parent. */
    void addChild(std::shared_ptr<ASTNode> child);
    /** @brief Get child count. */
    int getChildCount() const;
    /** @brief Get child by index or null if out of range. */
    std::shared_ptr<ASTNode> getChild(int index) const;

    /** @brief Get printable description of the node. */
    std::string toString() const;
    /** @brief Get depth from root (root depth is zero). */
    int getDepth() const;
};

#endif // ASTNODE_HPP
