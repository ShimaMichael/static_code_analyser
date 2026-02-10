#include "ViolationSink.hpp"
#include "../Rule/Rule.hpp"
#include <sstream>

std::string ViolationSink::buildKey(const std::shared_ptr<Violation>& violation) const {
    if (!violation) {
        return "";
    }

    std::ostringstream oss;
    const auto rule = violation->getRule();
    const auto file = violation->getFile();

    oss << (rule ? rule->getId() : "unknown-rule") << "|"
        << (file ? file->getPath() : "unknown-file") << "|"
        << violation->getLine() << "|"
        << violation->getColumn() << "|"
        << violation->getMessage();

    return oss.str();
}

bool ViolationSink::add(const std::shared_ptr<Violation>& violation) {
    if (!violation) {
        return false;
    }

    const std::string key = buildKey(violation);
    if (!seenKeys.insert(key).second) {
        return false;
    }

    violations.push_back(violation);
    return true;
}

int ViolationSink::addAll(const std::vector<std::shared_ptr<Violation>>& newViolations) {
    int added = 0;
    for (const auto& violation : newViolations) {
        if (add(violation)) {
            ++added;
        }
    }
    return added;
}

const std::vector<std::shared_ptr<Violation>>& ViolationSink::getViolations() const {
    return violations;
}

int ViolationSink::size() const {
    return static_cast<int>(violations.size());
}
