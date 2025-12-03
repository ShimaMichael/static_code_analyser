#ifndef SOURCEFILE_HPP
#define SOURCEFILE_HPP

#include <string>

class SourceFile {
private:
    std::string path;
    std::string checksum;
    std::string content;
    bool contentLoaded;

public:
    SourceFile(const std::string& path);
    ~SourceFile();

    // Getters
    std::string getPath() const;
    std::string getChecksum() const;
    std::string getContent() const;
    bool isContentLoaded() const;

    // File operations
    void loadContent();
    void computeChecksum();
    std::string getFileName() const;
    std::string getFileExtension() const;

    // Utility
    std::string toString() const;
};

#endif // SOURCEFILE_HPP
