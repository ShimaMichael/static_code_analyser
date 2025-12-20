#include "ASTNode.hpp"
#include <sstream>

ASTNode::ASTNode(NodeType type, const std::string& name, int line, int column)
    : type(type), name(name), line(line), column(column), parent(nullptr) {}

ASTNode::~ASTNode() {
    children.clear();
}

NodeType ASTNode::getType() const {
    return type;
}

std::string ASTNode::getName() const {
    return name;
}

int ASTNode::getLine() const {
    return line;
}

int ASTNode::getColumn() const {
    return column;
}

std::string ASTNode::getContent() const {
    return content;
}

std::shared_ptr<ASTNode> ASTNode::getParent() const {
    return parent;
}

const std::vector<std::shared_ptr<ASTNode>>& ASTNode::getChildren() const {
    return children;
}

void ASTNode::setContent(const std::string& content) {
    this->content = content;
}

void ASTNode::setParent(std::shared_ptr<ASTNode> parent) {
    this->parent = parent;
}

void ASTNode::addChild(std::shared_ptr<ASTNode> child) {
    if (child) {
        child->setParent(shared_from_this()); // Requires inheriting from enable_shared_from_this
        children.push_back(child);
    }
}

int ASTNode::getChildCount() const {
    return children.size();
}

std::shared_ptr<ASTNode> ASTNode::getChild(int index) const {
    if (index >= 0 && index < children.size()) {
        return children[index];
    }
    return nullptr;
}

std::string ASTNode::toString() const {
    std::ostringstream oss;
    oss << "ASTNode(" << static_cast<int>(type) << ", '" << name 
        << "', line " << line << ", children: " << children.size() << ")";
    return oss.str();
}

int ASTNode::getDepth() const {
    if (!parent) return 0;
    return parent->getDepth() + 1;
}
