#ifndef PROJECTMANAGER_HPP
#define PROJECTMANAGER_HPP

/**
 * Project lifecycle and source discovery manager.
 */

#include <string>
#include <vector>
#include <memory>
#include <map>
#include <filesystem>
#include "Project.hpp"

namespace fs = std::filesystem;

/**
 * Creates projects and discovers source files by pattern.
 */
class ProjectManager {
private:
    std::shared_ptr<Project> currentProject;
    std::map<std::string, std::shared_ptr<Project>> projects;

    std::vector<std::string> findSourceFiles(const std::string& rootPath,
                                             const std::vector<std::string>& patterns);
    bool matchesPattern(const std::string& filePath, const std::string& pattern) const;

public:
    /**
     * Construct project manager.
     */
    ProjectManager();

    /**
     * Destroy project manager.
     */
    ~ProjectManager();

    /**
     * Create a project definition.
     * @param name Project name.
     * @param language Language label.
     * @param rootPath Root path.
     * @return Created project.
     */
    std::shared_ptr<Project> createProject(const std::string& name,
                                          const std::string& language,
                                          const std::string& rootPath);

    /**
     * Open serialized project.
     * @param projectFilePath Project file path.
     * @return Opened project.
     */
    std::shared_ptr<Project> openProject(const std::string& projectFilePath);

    /**
     * Save project definition.
     * @param project Project object.
     * @param projectFilePath Output path.
     */
    void saveProject(const std::shared_ptr<Project>& project,
                    const std::string& projectFilePath);

    /**
     * Close project by id.
     * @param projectId Target project id.
     */
    void closeProject(const std::string& projectId);

    /**
     * Get current project.
     * @return Current project pointer.
     */
    std::shared_ptr<Project> getCurrentProject() const;

    /**
     * Set current project by id.
     * @param projectId Target id.
     */
    void setCurrentProject(const std::string& projectId);

    /**
     * Get project by id.
     * @param projectId Target id.
     * @return Project pointer or null.
     */
    std::shared_ptr<Project> getProject(const std::string& projectId) const;

    /**
     * Discover source files under root by patterns.
     * @param rootPath Root path.
     * @param patterns Glob-like patterns.
     * @return Source file list.
     */
    std::vector<std::shared_ptr<SourceFile>> discoverSourceFiles(
        const std::string& rootPath,
        const std::vector<std::string>& patterns);

    /**
     * Get all managed projects.
     * @return Immutable project map.
     */
    const std::map<std::string, std::shared_ptr<Project>>& getProjects() const;

    /**
     * Get managed project count.
     * @return Project count.
     */
    int getProjectCount() const;

    /**
     * Print managed project list.
     */
    void printProjects() const;

    /**
     * Get formatted manager description.
     * @return String form.
     */
    std::string toString() const;
};

#endif
