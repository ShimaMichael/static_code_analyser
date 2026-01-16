#include "ConfigManager.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

ConfigManager::ConfigManager() {}

ConfigManager::~ConfigManager() {
    settings.clear();
    includePaths.clear();
}

void ConfigManager::loadConfig(const std::string& configFilePath) {
    std::ifstream file(configFilePath);
    if (!file.is_open()) {
        std::cerr << "Cannot open config file: " << configFilePath << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Skip comments and empty lines
        if (line.empty() || line[0] == '#') continue;

        size_t delimiterPos = line.find('=');
        if (delimiterPos == std::string::npos) continue;

        std::string key = line.substr(0, delimiterPos);
        std::string value = line.substr(delimiterPos + 1);

        // Trim whitespace from key
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);

        // Trim whitespace from value
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);

        if (key == "rulePath") {
            rulePath = value;
        } else if (key == "includePath") {
            includePaths.push_back(value);
        } else {
            settings[key] = value;
        }
    }

    file.close();
}

void ConfigManager::loadConfigFromMap(const std::map<std::string, std::string>& configMap) {
    for (const auto& pair : configMap) {
        if (pair.first == "rulePath") {
            rulePath = pair.second;
        } else if (pair.first == "includePath") {
            includePaths.push_back(pair.second);
        } else {
            settings[pair.first] = pair.second;
        }
    }
}

std::string ConfigManager::getSetting(const std::string& key, const std::string& defaultValue) const {
    auto it = settings.find(key);
    if (it != settings.end()) {
        return it->second;
    }
    return defaultValue;
}

void ConfigManager::setSetting(const std::string& key, const std::string& value) {
    settings[key] = value;
}

bool ConfigManager::hasSetting(const std::string& key) const {
    return settings.find(key) != settings.end();
}

std::string ConfigManager::getRulePath() const {
    return rulePath;
}

void ConfigManager::setRulePath(const std::string& path) {
    rulePath = path;
}

const std::vector<std::string>& ConfigManager::getIncludePaths() const {
    return includePaths;
}

void ConfigManager::addIncludePath(const std::string& path) {
    // Check if path already exists
    if (std::find(includePaths.begin(), includePaths.end(), path) == includePaths.end()) {
        includePaths.push_back(path);
    }
}

void ConfigManager::setIncludePaths(const std::vector<std::string>& paths) {
    includePaths = paths;
}

void ConfigManager::printSettings() const {
    std::cout << "=== Configuration Settings ===" << std::endl;
    std::cout << "Rule Path: " << rulePath << std::endl;
    std::cout << "Include Paths:" << std::endl;
    for (const auto& path : includePaths) {
        std::cout << "  - " << path << std::endl;
    }
    std::cout << "Additional Settings:" << std::endl;
    for (const auto& pair : settings) {
        std::cout << "  " << pair.first << " = " << pair.second << std::endl;
    }
}

std::map<std::string, std::string> ConfigManager::getAllSettings() const {
    return settings;
}
