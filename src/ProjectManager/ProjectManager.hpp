#ifndef PROJECTMANAGER_HPP
#define PROJECTMANAGER_HPP

#include <string>
#include <vector>
#include <memory>
#include <map>
#include <filesystem>
#include "Project.hpp"

namespace fs = std::filesystem;

class ProjectManager {
private:
    std::shared_ptr<Project> currentProject;
    std::map<std::string, std::shared_ptr<Project>> projects;

    // Helper methods
    std::vector<std::string> findSourceFiles(const std::string& rootPath,
                                             const std::vector<std::string>& patterns);
    bool matchesPattern(const std::string& filePath, const std::string& pattern) const;

public:
    ProjectManager();
    ~ProjectManager();

    // Project creation and management
    std::shared_ptr<Project> createProject(const std::string& name,
                                          const std::string& language,
                                          const std::string& rootPath);
    
    std::shared_ptr<Project> openProject(const std::string& projectFilePath);
    void saveProject(const std::shared_ptr<Project>& project,
                    const std::string& projectFilePath);
    void closeProject(const std::string& projectId);

    // Project access
    std::shared_ptr<Project> getCurrentProject() const;
    void setCurrentProject(const std::string& projectId);
    std::shared_ptr<Project> getProject(const std::string& projectId) const;

    // Source file discovery
    std::vector<std::shared_ptr<SourceFile>> discoverSourceFiles(
        const std::string& rootPath,
        const std::vector<std::string>& patterns);

    // Project listing
    const std::map<std::string, std::shared_ptr<Project>>& getProjects() const;
    int getProjectCount() const;

    // Utility
    void printProjects() const;
    std::string toString() const;
};

#endif // PROJECTMANAGER_HPP
