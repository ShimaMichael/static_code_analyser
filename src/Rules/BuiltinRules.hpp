#ifndef BUILTINRULES_HPP
#define BUILTINRULES_HPP

#include <iosfwd>
#include <memory>

class StaticAnalyser;

void registerBuiltinRules(
    const std::shared_ptr<StaticAnalyser>& analyser,
    int maxLineLen,
    std::ostream& out);

#endif
