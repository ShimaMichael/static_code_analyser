#ifndef ASTNODE_HPP
#define ASTNODE_HPP

#include <string>
#include <vector>
#include <memory>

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
    ASTNode(NodeType type, const std::string& name, int line, int column);
    ~ASTNode();

    // Getters
    NodeType getType() const;
    std::string getName() const;
    int getLine() const;
    int getColumn() const;
    std::string getContent() const;
    std::shared_ptr<ASTNode> getParent() const;
    const std::vector<std::shared_ptr<ASTNode>>& getChildren() const;

    // Setters
    void setContent(const std::string& content);
    void setParent(std::shared_ptr<ASTNode> parent);

    // Tree operations
    void addChild(std::shared_ptr<ASTNode> child);
    int getChildCount() const;
    std::shared_ptr<ASTNode> getChild(int index) const;

    // Utility
    std::string toString() const;
    int getDepth() const;
};

#endif // ASTNODE_HPP
