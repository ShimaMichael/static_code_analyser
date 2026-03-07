#include "WorkerThread.hpp"
#include "../Tokens/Tokeniser.hpp"
#include "../AST/ASTParser.hpp"
#include "../Analyser/AnalysisContext.hpp"
#include "../Rule/RuleManager.hpp"
#include "../cache/CacheManager.hpp"
#include <iostream>
#include <sstream>

WorkerThread::WorkerThread(int id,
                           std::shared_ptr<Tokeniser> tokeniser,
                           std::shared_ptr<ASTParser> parser,
                           std::shared_ptr<RuleManager> ruleManager,
                           std::shared_ptr<CacheManager> cacheManager)
    : threadId(id), tokeniser(tokeniser), parser(parser),
      ruleManager(ruleManager), cacheManager(cacheManager) {}

WorkerThread::~WorkerThread() {}

std::vector<std::shared_ptr<Violation>> WorkerThread::analyzeFile(
    const std::shared_ptr<SourceFile>& sourceFile) {
    
    if (!sourceFile || !tokeniser || !parser || !ruleManager || !cacheManager) {
        return std::vector<std::shared_ptr<Violation>>();
    }

    std::vector<std::shared_ptr<Violation>> violations;
    std::string filePath = sourceFile->getPath();

    try {
        // Step 1: Tokenize (check cache first)
        std::vector<std::shared_ptr<Token>> tokens;
        if (cacheManager->hasTokens(filePath)) {
            tokens = cacheManager->getTokens(filePath);
        } else {
            tokens = tokeniser->tokenize(sourceFile);
            cacheManager->storeTokens(filePath, tokens);
        }

        // Step 2: Parse AST (check cache first)
        std::shared_ptr<ASTNode> ast;
        if (cacheManager->hasAST(filePath)) {
            ast = cacheManager->getAST(filePath);
        } else {
            ast = parser->parse(tokens);
            if (ast) {
                cacheManager->storeAST(filePath, ast);
            }
        }

        // Step 3: Apply rules
        if (ast) {
            AnalysisContext context(sourceFile, ast, tokens);
            violations = ruleManager->applyRules(context);
            cacheManager->storeViolations(filePath, violations);
        }

    } catch (const std::exception& e) {
        std::cerr << "Error analyzing file " << filePath 
                  << " in thread " << threadId << ": " << e.what() << std::endl;
    }

    return violations;
}

int WorkerThread::getThreadId() const {
    return threadId;
}

std::shared_ptr<Tokeniser> WorkerThread::getTokeniser() const {
    return tokeniser;
}

std::shared_ptr<ASTParser> WorkerThread::getParser() const {
    return parser;
}

std::shared_ptr<RuleManager> WorkerThread::getRuleManager() const {
    return ruleManager;
}

std::shared_ptr<CacheManager> WorkerThread::getCacheManager() const {
    return cacheManager;
}

std::string WorkerThread::toString() const {
    std::ostringstream oss;
    oss << "WorkerThread(id=" << threadId << ")";
    return oss.str();
}
