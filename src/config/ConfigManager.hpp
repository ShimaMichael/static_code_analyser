#ifndef CONFIGMANAGER_HPP
#define CONFIGMANAGER_HPP

#include <map>
#include <string>
#include <vector>
#include <memory>

class ConfigManager {
private:
    std::map<std::string, std::string> settings;
    std::string rulePath;
    std::vector<std::string> includePaths;

public:
    ConfigManager();
    ~ConfigManager();

    // Configuration loading
    void loadConfig(const std::string& configFilePath);
    void loadConfigFromMap(const std::map<std::string, std::string>& configMap);

    // Setting management
    std::string getSetting(const std::string& key, const std::string& defaultValue = "") const;
    void setSetting(const std::string& key, const std::string& value);
    bool hasSetting(const std::string& key) const;

    // Rule path
    std::string getRulePath() const;
    void setRulePath(const std::string& path);

    // Include paths
    const std::vector<std::string>& getIncludePaths() const;
    void addIncludePath(const std::string& path);
    void setIncludePaths(const std::vector<std::string>& paths);

    // Utility
    void printSettings() const;
    std::map<std::string, std::string> getAllSettings() const;
};

#endif // CONFIGMANAGER_HPP
