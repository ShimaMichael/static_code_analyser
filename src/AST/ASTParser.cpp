#include "ASTParser.hpp"
#include <iostream>
#include <stdexcept>

ASTParser::ASTParser() : currentPos(0) {}

ASTParser::~ASTParser() {}

std::shared_ptr<Token> ASTParser::current() const {
    if (currentPos < tokens.size()) {
        return tokens[currentPos];
    }
    return nullptr;
}

std::shared_ptr<Token> ASTParser::peek(int offset) const {
    if (currentPos + offset < tokens.size()) {
        return tokens[currentPos + offset];
    }
    return nullptr;
}

std::shared_ptr<Token> ASTParser::advance() {
    auto token = current();
    if (!isAtEnd()) {
        currentPos++;
    }
    return token;
}

bool ASTParser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

bool ASTParser::check(TokenType type) const {
    if (isAtEnd()) return false;
    auto tok = current();
    return tok && tok->getType() == type;
}

void ASTParser::consume(TokenType type, const std::string& message) {
    if (check(type)) {
        advance();
        return;
    }
    throw std::runtime_error(message);
}

std::shared_ptr<ASTNode> ASTParser::parseProgram() {
    auto program = std::make_shared<ASTNode>(NodeType::PROGRAM, "Program", 1, 1);

    while (!isAtEnd()) {
        auto stmt = parseStatement();
        if (stmt) {
            program->addChild(stmt);
        }
    }

    return program;
}

std::shared_ptr<ASTNode> ASTParser::parseStatement() {
    auto tok = current();
    if (!tok) return nullptr;

    // Function definition
    if (tok->isType(TokenType::KEYWORD)) {
        if (tok->getLexeme() == "void" || tok->getLexeme() == "int" ||
            tok->getLexeme() == "float" || tok->getLexeme() == "double" ||
            tok->getLexeme() == "char" || tok->getLexeme() == "bool") {
            
            // Check if it's a function definition
            auto next = peek(1);
            if (next && next->getType() == TokenType::IDENTIFIER) {
                auto next2 = peek(2);
                if (next2 && next2->isType(TokenType::PUNCTUATION) && next2->getLexeme() == "(") {
                    return parseFunctionDef();
                }
            }
        }
    }

    // Class definition
    if (tok->getLexeme() == "class") {
        return parseClassDef();
    }

    // Block
    if (tok->isType(TokenType::PUNCTUATION) && tok->getLexeme() == "{") {
        return parseBlock();
    }

    // Simple statement
    auto stmt = std::make_shared<ASTNode>(NodeType::STATEMENT, "Statement", 
                                          tok->getLine(), tok->getColumn());
    stmt->setContent(tok->getLexeme());
    advance();

    // Consume until semicolon or newline
    while (!isAtEnd() && !check(TokenType::PUNCTUATION)) {
        advance();
    }

    if (check(TokenType::PUNCTUATION) && current()->getLexeme() == ";") {
        advance();
    }

    return stmt;
}

std::shared_ptr<ASTNode> ASTParser::parseBlock() {
    auto tok = current();
    auto block = std::make_shared<ASTNode>(NodeType::BLOCK, "Block",
                                           tok->getLine(), tok->getColumn());

    consume(TokenType::PUNCTUATION, "Expected '{'");

    while (!isAtEnd() && !(check(TokenType::PUNCTUATION) && current()->getLexeme() == "}")) {
        auto stmt = parseStatement();
        if (stmt) {
            block->addChild(stmt);
        }
    }

    consume(TokenType::PUNCTUATION, "Expected '}'");

    return block;
}

std::shared_ptr<ASTNode> ASTParser::parseFunctionDef() {
    auto tok = current();
    auto returnType = tok->getLexeme();
    advance();

    auto nameToken = current();
    if (!nameToken || nameToken->getType() != TokenType::IDENTIFIER) {
        throw std::runtime_error("Expected function name");
    }

    std::string funcName = nameToken->getLexeme();
    advance();

    auto funcDef = std::make_shared<ASTNode>(NodeType::FUNCTION_DEF, funcName,
                                             tok->getLine(), tok->getColumn());
    funcDef->setContent("return_type: " + returnType);

    // Parse parameters
    consume(TokenType::PUNCTUATION, "Expected '('");

    while (!isAtEnd() && !(check(TokenType::PUNCTUATION) && current()->getLexeme() == ")")) {
        advance();
    }

    consume(TokenType::PUNCTUATION, "Expected ')'");

    // Parse function body
    if (check(TokenType::PUNCTUATION) && current()->getLexeme() == "{") {
        auto body = parseBlock();
        funcDef->addChild(body);
    }

    return funcDef;
}

std::shared_ptr<ASTNode> ASTParser::parseClassDef() {
    auto tok = current();
    advance(); // consume 'class'

    auto nameToken = current();
    if (!nameToken || nameToken->getType() != TokenType::IDENTIFIER) {
        throw std::runtime_error("Expected class name");
    }

    std::string className = nameToken->getLexeme();
    auto classDef = std::make_shared<ASTNode>(NodeType::CLASS_DEF, className,
                                              tok->getLine(), tok->getColumn());

    advance(); // consume class name

    // Parse class body
    if (check(TokenType::PUNCTUATION) && current()->getLexeme() == "{") {
        auto body = parseBlock();
        classDef->addChild(body);
    }

    return classDef;
}

std::shared_ptr<ASTNode> ASTParser::parseExpression() {
    auto tok = current();
    if (!tok) return nullptr;

    auto expr = std::make_shared<ASTNode>(NodeType::EXPRESSION, "Expression",
                                          tok->getLine(), tok->getColumn());
    expr->setContent(tok->getLexeme());
    advance();

    return expr;
}

std::shared_ptr<ASTNode> ASTParser::parseDeclaration() {
    auto tok = current();
    if (!tok) return nullptr;

    auto decl = std::make_shared<ASTNode>(NodeType::DECLARATION, "Declaration",
                                          tok->getLine(), tok->getColumn());
    decl->setContent(tok->getLexeme());
    advance();

    return decl;
}

std::shared_ptr<ASTNode> ASTParser::parse(const std::vector<std::shared_ptr<Token>>& tokenList) {
    if (tokenList.empty()) {
        return nullptr;
    }

    tokens = tokenList;
    currentPos = 0;

    return parseProgram();
}

void ASTParser::reset() {
    currentPos = 0;
    tokens.clear();
}

bool ASTParser::isAtEnd() const {
    return currentPos >= tokens.size();
}

int ASTParser::getPosition() const {
    return currentPos;
}
