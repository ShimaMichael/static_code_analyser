#include "catch.hpp"
#include "../src/source/SourceFile.hpp"
#include <fstream>
#include <cstdio>
#include <string>

static std::string createTempSource(const std::string& content) {
    const std::string path = "temp_sourcefile_test.cpp";
    std::ofstream out(path);
    out << content;
    out.close();
    return path;
}

TEST_CASE("SourceFile loads content and computes metadata", "[SourceFile]") {
    const std::string path = createTempSource("int main() { return 0; }\n");

    SourceFile sf(path);
    REQUIRE_FALSE(sf.isContentLoaded());

    sf.loadContent();

    REQUIRE(sf.isContentLoaded());
    REQUIRE(sf.getContent().find("return 0") != std::string::npos);
    REQUIRE_FALSE(sf.getChecksum().empty());
    REQUIRE(sf.getFileExtension() == ".cpp");
    REQUIRE(sf.getFileName() == "temp_sourcefile_test.cpp");

    std::remove(path.c_str());
}

TEST_CASE("SourceFile throws for missing file", "[SourceFile]") {
    SourceFile sf("missing_file_987654.cpp");
    REQUIRE_THROWS(sf.loadContent());
}

TEST_CASE("SourceFile path helpers work before loading content", "[SourceFile]") {
    SourceFile sf("nested/path/example.test.hpp");

    REQUIRE(sf.getPath() == "nested/path/example.test.hpp");
    REQUIRE(sf.getFileName() == "example.test.hpp");
    REQUIRE(sf.getFileExtension() == ".hpp");
    REQUIRE_FALSE(sf.isContentLoaded());
    REQUIRE(sf.getContent().empty());
    REQUIRE(sf.getChecksum().empty());
}

TEST_CASE("SourceFile loadContent is idempotent and toString reflects loaded state", "[SourceFile]") {
    const std::string path = createTempSource("line1\nline2\n");
    SourceFile sf(path);

    sf.loadContent();
    const std::string firstContent = sf.getContent();
    const std::string firstChecksum = sf.getChecksum();
    const std::string description = sf.toString();

    sf.loadContent();

    REQUIRE(sf.isContentLoaded());
    REQUIRE(sf.getContent() == firstContent);
    REQUIRE(sf.getChecksum() == firstChecksum);
    REQUIRE(description.find("loaded=1") != std::string::npos);
    REQUIRE(description.find("SourceFile(" + path) != std::string::npos);

    std::remove(path.c_str());
}
