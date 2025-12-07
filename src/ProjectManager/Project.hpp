#ifndef PROJECT_HPP
#define PROJECT_HPP

#include <string>
#include <vector>
#include <memory>
#include <map>
#include "../Rule/Rule.hpp"
#include "../source/SourceFile.hpp"

// Forward declaration
class ConfigManager;

class Project {
private:
    std::string id;
    std::string name;
    std::string rootPath;
    LanguageType language;
    std::vector<std::shared_ptr<SourceFile>> sourceFiles;
    std::shared_ptr<ConfigManager> config;

public:
    Project(const std::string& id, const std::string& name,
            const std::string& rootPath, LanguageType language);
    ~Project();

    // Getters
    std::string getId() const;
    std::string getName() const;
    std::string getRootPath() const;
    LanguageType getLanguage() const;
    const std::vector<std::shared_ptr<SourceFile>>& getSourceFiles() const;
    std::shared_ptr<ConfigManager> getConfig() const;

    // File management
    void addFile(std::shared_ptr<SourceFile> file);
    void removeFile(const std::string& filePath);
    std::shared_ptr<SourceFile> getFile(const std::string& filePath) const;
    int getFileCount() const;

    // Configuration
    void setConfig(std::shared_ptr<ConfigManager> config);

    // Utility
    std::string toString() const;
};

#endif // PROJECT_HPP
