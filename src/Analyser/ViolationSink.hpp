#ifndef VIOLATIONSINK_HPP
#define VIOLATIONSINK_HPP

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>
#include "../violation/Violation.hpp"

class ViolationSink {
private:
    std::vector<std::shared_ptr<Violation>> violations;
    std::unordered_set<std::string> seenKeys;

    std::string buildKey(const std::shared_ptr<Violation>& violation) const;

public:
    bool add(const std::shared_ptr<Violation>& violation);
    int addAll(const std::vector<std::shared_ptr<Violation>>& newViolations);

    const std::vector<std::shared_ptr<Violation>>& getViolations() const;
    int size() const;
};

#endif // VIOLATIONSINK_HPP
