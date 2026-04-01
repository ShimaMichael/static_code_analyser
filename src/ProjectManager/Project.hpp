#ifndef PROJECT_HPP
#define PROJECT_HPP

/**
 * Project domain model containing metadata and discovered source files.
 */

#include <string>
#include <vector>
#include <memory>
#include <map>
#include "../Rule/Rule.hpp"
#include "../source/SourceFile.hpp"

class ConfigManager;

/**
 * Represents one analyzed code project.
 */
class Project {
private:
    std::string id;
    std::string name;
    std::string rootPath;
    LanguageType language;
    std::vector<std::shared_ptr<SourceFile>> sourceFiles;
    std::shared_ptr<ConfigManager> config;

public:
    /**
     * Construct project object.
     * @param id Project id.
     * @param name Project name.
     * @param rootPath Project root path.
     * @param language Language type.
     */
    Project(const std::string& id, const std::string& name,
            const std::string& rootPath, LanguageType language);

    /**
     * Destroy project object.
     */
    ~Project();

    /**
     * Get project id.
     * @return Id value.
     */
    std::string getId() const;

    /**
     * Get project name.
     * @return Name value.
     */
    std::string getName() const;

    /**
     * Get root path.
     * @return Root path.
     */
    std::string getRootPath() const;

    /**
     * Get language type.
     * @return Language enum.
     */
    LanguageType getLanguage() const;

    /**
     * Get source files.
     * @return Immutable source file list.
     */
    const std::vector<std::shared_ptr<SourceFile>>& getSourceFiles() const;

    /**
     * Get config object.
     * @return Config manager pointer.
     */
    std::shared_ptr<ConfigManager> getConfig() const;

    /**
     * Add source file.
     * @param file Source file pointer.
     */
    void addFile(std::shared_ptr<SourceFile> file);

    /**
     * Remove source file by path.
     * @param filePath Source file path.
     */
    void removeFile(const std::string& filePath);

    /**
     * Get source file by path.
     * @param filePath Source file path.
     * @return Matching source file or null.
     */
    std::shared_ptr<SourceFile> getFile(const std::string& filePath) const;

    /**
     * Get source file count.
     * @return File count.
     */
    int getFileCount() const;

    /**
     * Attach configuration manager.
     * @param config Config manager pointer.
     */
    void setConfig(std::shared_ptr<ConfigManager> config);

    /**
     * Get formatted project description.
     * @return String form.
     */
    std::string toString() const;
};

#endif
