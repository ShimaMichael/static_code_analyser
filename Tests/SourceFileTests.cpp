#include "catch.hpp"
#include "../src/source/SourceFile.hpp"
#include <fstream>
#include <cstdio>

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
