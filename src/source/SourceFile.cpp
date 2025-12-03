#include "SourceFile.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

SourceFile::SourceFile(const std::string& path)
    : path(path), contentLoaded(false) {}

SourceFile::~SourceFile() {}

std::string SourceFile::getPath() const {
    return path;
}

std::string SourceFile::getChecksum() const {
    return checksum;
}

std::string SourceFile::getContent() const {
    return content;
}

bool SourceFile::isContentLoaded() const {
    return contentLoaded;
}

void SourceFile::loadContent() {
    if (contentLoaded) return;

    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    content = buffer.str();
    file.close();
    contentLoaded = true;

    computeChecksum();
}

void SourceFile::computeChecksum() {
    // Simple checksum (in production, use MD5 or SHA256)
    std::hash<std::string> hasher;
    checksum = std::to_string(hasher(content));
}

std::string SourceFile::getFileName() const {
    size_t lastSlash = path.find_last_of("/\\");
    return (lastSlash == std::string::npos) ? path : path.substr(lastSlash + 1);
}

std::string SourceFile::getFileExtension() const {
    size_t lastDot = path.find_last_of(".");
    if (lastDot == std::string::npos) return "";
    return path.substr(lastDot);
}

std::string SourceFile::toString() const {
    std::ostringstream oss;
    oss << "SourceFile(" << path << ", loaded=" << contentLoaded 
        << ", checksum=" << checksum.substr(0, 8) << "...)";
    return oss.str();
}
