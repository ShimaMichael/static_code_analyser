#ifndef SOURCEFILE_HPP
#define SOURCEFILE_HPP

/**
 * Source file abstraction with lazy-loaded content and metadata.
 */

#include <string>

/**
 * Represents one file analyzed by the static analyzer.
 */
class SourceFile {
private:
    std::string path;
    std::string checksum;
    std::string content;
    bool contentLoaded;

public:
    /**
     * Construct source file object.
     * @param path Absolute or relative file path.
     */
    SourceFile(const std::string& path);

    /**
     * Destroy source file object.
     */
    ~SourceFile();

    /**
     * Get file path.
     * @return Path value.
     */
    std::string getPath() const;

    /**
     * Get content checksum.
     * @return Checksum string.
     */
    std::string getChecksum() const;

    /**
     * Get file content.
     * @return File text.
     */
    std::string getContent() const;

    /**
     * Check content loaded state.
     * @return True if content already loaded.
     */
    bool isContentLoaded() const;

    /**
     * Load content from disk.
     */
    void loadContent();

    /**
     * Compute content checksum.
     */
    void computeChecksum();

    /**
     * Get file name without path.
     * @return File name.
     */
    std::string getFileName() const;

    /**
     * Get file extension including dot.
     * @return Extension string.
     */
    std::string getFileExtension() const;

    /**
     * Get formatted source file description.
     * @return String form.
     */
    std::string toString() const;
};

#endif
