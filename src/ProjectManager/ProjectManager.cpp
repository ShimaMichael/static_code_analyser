#include "ProjectManager.hpp"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <uuid/uuid.h>

ProjectManager::ProjectManager() : currentProject(nullptr) {}

ProjectManager::~ProjectManager() {
    projects.clear();
}

std::shared_ptr<Project> ProjectManager::createProject(
    const std::string& name,
    const std::string& language,
    const std::string& rootPath) {
    
    // Generate unique project ID
    uuid_t uuid;
    uuid_generate(uuid);
    char uuid_str[37];
    uuid_unparse(uuid, uuid_str);
    std::string projectId(uuid_str);

    // Parse language
    LanguageType lang = LanguageType::UNKNOWN;
    if (language == "cpp" || language == "C++") lang = LanguageType::CPP;
    else if (language == "java") lang = LanguageType::JAVA;
    else if (language == "python") lang = LanguageType::PYTHON;
    else if (language == "javascript") lang = LanguageType::JAVASCRIPT;
    else if (language == "csharp") lang = LanguageType::CSHARP;

    // Create project
    auto project = std::make_shared<Project>(projectId, name, rootPath, lang);
    projects[projectId] = project;
    currentProject = project;

    std::cout << "Created project: " << name << " (ID: " << projectId << ")" << std::endl;
    return project;
}

std::shared_ptr<Project> ProjectManager::openProject(const std::string& projectFilePath) {
    // Simple implementation: load project from JSON or config file
    // For now, just create a placeholder
    std::ifstream file(projectFilePath);
    if (!file.is_open()) {
        std::cerr << "Cannot open project file: " << projectFilePath << std::endl;
        return nullptr;
    }

    // Parse project metadata (simplified JSON)
    std::string line;
    std::string projectId, projectName, rootPath, language;

    while (std::getline(file, line)) {
        if (line.find("\"id\"") != std::string::npos) {
            size_t start = line.find(':') + 2;
            size_t end = line.find('"', start + 1);
            projectId = line.substr(start, end - start);
        }
        if (line.find("\"name\"") != std::string::npos) {
            size_t start = line.find(':') + 2;
            size_t end = line.find('"', start + 1);
            projectName = line.substr(start, end - start);
        }
        if (line.find("\"rootPath\"") != std::string::npos) {
            size_t start = line.find(':') + 2;
            size_t end = line.find('"', start + 1);
            rootPath = line.substr(start, end - start);
        }
        if (line.find("\"language\"") != std::string::npos) {
            size_t start = line.find(':') + 2;
            size_t end = line.find('"', start + 1);
            language = line.substr(start, end - start);
        }
    }

    file.close();

    // Parse language
    LanguageType lang = LanguageType::UNKNOWN;
    if (language == "cpp") lang = LanguageType::CPP;
    else if (language == "java") lang = LanguageType::JAVA;
    else if (language == "python") lang = LanguageType::PYTHON;

    auto project = std::make_shared<Project>(projectId, projectName, rootPath, lang);
    projects[projectId] = project;
    currentProject = project;

    std::cout << "Opened project: " << projectName << std::endl;
    return project;
}

void ProjectManager::saveProject(const std::shared_ptr<Project>& project,
                                 const std::string& projectFilePath) {
    if (!project) return;

    std::ofstream file(projectFilePath);
    if (!file.is_open()) {
        std::cerr << "Cannot open file for writing: " << projectFilePath << std::endl;
        return;
    }

    // Write project metadata as JSON
    file << "{\n";
    file << "  \"id\": \"" << project->getId() << "\",\n";
    file << "  \"name\": \"" << project->getName() << "\",\n";
    file << "  \"rootPath\": \"" << project->getRootPath() << "\",\n";
    file << "  \"language\": \"";
    
    switch (project->getLanguage()) {
        case LanguageType::CPP: file << "cpp"; break;
        case LanguageType::JAVA: file << "java"; break;
        case LanguageType::PYTHON: file << "python"; break;
        case LanguageType::JAVASCRIPT: file << "javascript"; break;
        case LanguageType::CSHARP: file << "csharp"; break;
        default: file << "unknown"; break;
    }
    
    file << "\",\n";
    file << "  \"fileCount\": " << project->getFileCount() << "\n";
    file << "}\n";

    file.close();
    std::cout << "Saved project to: " << projectFilePath << std::endl;
}

void ProjectManager::closeProject(const std::string& projectId) {
    projects.erase(projectId);
    if (currentProject && currentProject->getId() == projectId) {
        currentProject = nullptr;
    }
}

std::shared_ptr<Project> ProjectManager::getCurrentProject() const {
    return currentProject;
}

void ProjectManager::setCurrentProject(const std::string& projectId) {
    auto it = projects.find(projectId);
    if (it != projects.end()) {
        currentProject = it->second;
    }
}

std::shared_ptr<Project> ProjectManager::getProject(const std::string& projectId) const {
    auto it = projects.find(projectId);
    if (it != projects.end()) {
        return it->second;
    }
    return nullptr;
}

bool ProjectManager::matchesPattern(const std::string& filePath, const std::string& pattern) const {
    // Simple pattern matching: *.cpp, *.h, etc.
    if (pattern == "*") return true;
    
    if (pattern[0] == '*') {
        std::string ext = pattern.substr(1);
        return filePath.size() >= ext.size() &&
               filePath.compare(filePath.size() - ext.size(), ext.size(), ext) == 0;
    }
    
    return filePath.find(pattern) != std::string::npos;
}

std::vector<std::string> ProjectManager::findSourceFiles(
    const std::string& rootPath,
    const std::vector<std::string>& patterns) {
    
    std::vector<std::string> files;
    
    try {
        for (const auto& entry : fs::recursive_directory_iterator(rootPath)) {
            if (entry.is_regular_file()) {
                std::string filePath = entry.path().string();
                
                // Check if file matches any pattern
                for (const auto& pattern : patterns) {
                    if (matchesPattern(filePath, pattern)) {
                        files.push_back(filePath);
                        break;
                    }
                }
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error discovering files: " << e.what() << std::endl;
    }

    return files;
}

std::vector<std::shared_ptr<SourceFile>> ProjectManager::discoverSourceFiles(
    const std::string& rootPath,
    const std::vector<std::string>& patterns) {
    
    std::vector<std::shared_ptr<SourceFile>> sourceFiles;
    auto filePaths = findSourceFiles(rootPath, patterns);

    for (const auto& path : filePaths) {
        sourceFiles.push_back(std::make_shared<SourceFile>(path));
    }

    return sourceFiles;
}

const std::map<std::string, std::shared_ptr<Project>>& ProjectManager::getProjects() const {
    return projects;
}

int ProjectManager::getProjectCount() const {
    return projects.size();
}

void ProjectManager::printProjects() const {
    std::cout << "=== Projects (" << projects.size() << ") ===" << std::endl;
    for (const auto& pair : projects) {
        std::cout << "  " << pair.second->toString() << std::endl;
    }
}

std::string ProjectManager::toString() const {
    std::ostringstream oss;
    oss << "ProjectManager(projects=" << projects.size();
    if (currentProject) {
        oss << ", current=" << currentProject->getName();
    }
    oss << ")";
    return oss.str();
}
