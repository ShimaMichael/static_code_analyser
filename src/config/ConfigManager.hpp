#ifndef CONFIGMANAGER_HPP
#define CONFIGMANAGER_HPP

/**
 * Runtime configuration store for analyzer settings.
 */

#include <map>
#include <string>
#include <vector>
#include <memory>

/**
 * Handles setting values, include paths, and rule path configuration.
 */
class ConfigManager {
private:
    std::map<std::string, std::string> settings;
    std::string rulePath;
    std::vector<std::string> includePaths;

public:
    /**
     * Construct configuration manager.
     */
    ConfigManager();

    /**
     * Destroy configuration manager.
     */
    ~ConfigManager();

    /**
     * Load settings from config file.
     * @param configFilePath Input config file path.
     */
    void loadConfig(const std::string& configFilePath);

    /**
     * Load settings from key/value map.
     * @param configMap Input setting map.
     */
    void loadConfigFromMap(const std::map<std::string, std::string>& configMap);

    /**
     * Get one setting by key.
     * @param key Setting key.
     * @param defaultValue Default fallback value.
     * @return Stored value or default.
     */
    std::string getSetting(const std::string& key, const std::string& defaultValue = "") const;

    /**
     * Set one setting key/value.
     * @param key Setting key.
     * @param value Setting value.
     */
    void setSetting(const std::string& key, const std::string& value);

    /**
     * Check if setting exists.
     * @param key Setting key.
     * @return True if present.
     */
    bool hasSetting(const std::string& key) const;

    /**
     * Get configured rule path.
     * @return Rule path string.
     */
    std::string getRulePath() const;

    /**
     * Set configured rule path.
     * @param path Rule path string.
     */
    void setRulePath(const std::string& path);

    /**
     * Get include path list.
     * @return Immutable include path vector.
     */
    const std::vector<std::string>& getIncludePaths() const;

    /**
     * Append one include path.
     * @param path Include path value.
     */
    void addIncludePath(const std::string& path);

    /**
     * Replace include path list.
     * @param paths Include path vector.
     */
    void setIncludePaths(const std::vector<std::string>& paths);

    /**
     * Print loaded settings.
     */
    void printSettings() const;

    /**
     * Get all stored settings.
     * @return Setting map copy.
     */
    std::map<std::string, std::string> getAllSettings() const;
};

#endif
