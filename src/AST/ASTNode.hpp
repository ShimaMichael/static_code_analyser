#ifndef ASTNODE_HPP
#define ASTNODE_HPP

/**
 * AST node definitions for lightweight structural parsing.
 */

#include <string>
#include <vector>
#include <memory>

/**
 * Node categories used by the lightweight parser.
 */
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
 * Tree node used to represent parsed source structure.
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
    /**
     * Construct a node with location metadata.
     * @param type Node category.
     * @param name Node label.
     * @param line Source line.
     * @param column Source column.
     */
    ASTNode(NodeType type, const std::string& name, int line, int column);
    /**
     * Destroy the node.
     */
    ~ASTNode();

    /**
     * Get node type.
     * @return Node type.
     */
    NodeType getType() const;
    /**
     * Get node name label.
     * @return Node name.
     */
    std::string getName() const;
    /**
     * Get source line for this node.
     * @return 1-based line.
     */
    int getLine() const;
    /**
     * Get source column for this node.
     * @return 1-based column.
     */
    int getColumn() const;
    /**
     * Get free-form node content payload.
     * @return Content string.
     */
    std::string getContent() const;
    /**
     * Get parent node, if any.
     * @return Parent node or null.
     */
    std::shared_ptr<ASTNode> getParent() const;
    /**
     * Get child nodes.
     * @return Immutable child list.
     */
    const std::vector<std::shared_ptr<ASTNode>>& getChildren() const;

    /**
     * Set node content payload.
     * @param content Node content text.
     */
    void setContent(const std::string& content);
    /**
     * Set parent node reference.
     * @param parent Parent node.
     */
    void setParent(std::shared_ptr<ASTNode> parent);

    /**
     * Append a child node and set its parent.
     * @param child Child node to append.
     */
    void addChild(std::shared_ptr<ASTNode> child);
    /**
     * Get child count.
     * @return Number of child nodes.
     */
    int getChildCount() const;
    /**
     * Get child by index or null if out of range.
     * @param index Child index.
     * @return Child node or null.
     */
    std::shared_ptr<ASTNode> getChild(int index) const;

    /**
     * Get printable description of the node.
     * @return Formatted node string.
     */
    std::string toString() const;
    /**
     * Get depth from root (root depth is zero).
     * @return Node depth.
     */
    int getDepth() const;
};

#endif
