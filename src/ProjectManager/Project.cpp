#include "Project.hpp"
#include <algorithm>
#include <sstream>

Project::Project(const std::string& id, const std::string& name,
                 const std::string& rootPath, LanguageType language)
    : id(id), name(name), rootPath(rootPath), language(language), config(nullptr) {}

Project::~Project() {
    sourceFiles.clear();
}

std::string Project::getId() const {
    return id;
}

std::string Project::getName() const {
    return name;
}

std::string Project::getRootPath() const {
    return rootPath;
}

LanguageType Project::getLanguage() const {
    return language;
}

const std::vector<std::shared_ptr<SourceFile>>& Project::getSourceFiles() const {
    return sourceFiles;
}

std::shared_ptr<ConfigManager> Project::getConfig() const {
    return config;
}

void Project::addFile(std::shared_ptr<SourceFile> file) {
    if (file) {
        // Check if file already exists
        if (getFile(file->getPath()) == nullptr) {
            sourceFiles.push_back(file);
        }
    }
}

void Project::removeFile(const std::string& filePath) {
    sourceFiles.erase(
        std::remove_if(sourceFiles.begin(), sourceFiles.end(),
                       [&filePath](const std::shared_ptr<SourceFile>& f) {
                           return f->getPath() == filePath;
                       }),
        sourceFiles.end());
}

std::shared_ptr<SourceFile> Project::getFile(const std::string& filePath) const {
    auto it = std::find_if(sourceFiles.begin(), sourceFiles.end(),
                           [&filePath](const std::shared_ptr<SourceFile>& f) {
                               return f->getPath() == filePath;
                           });
    return (it != sourceFiles.end()) ? *it : nullptr;
}

int Project::getFileCount() const {
    return sourceFiles.size();
}

void Project::setConfig(std::shared_ptr<ConfigManager> config) {
    this->config = config;
}

std::string Project::toString() const {
    std::ostringstream oss;
    oss << "Project(" << id << ", " << name << ", files=" << sourceFiles.size() << ")";
    return oss.str();
}
