#ifndef VIOLATIONSINK_HPP
#define VIOLATIONSINK_HPP

/**
 * Deduplicating collector for rule violations.
 */

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>
#include "../violation/Violation.hpp"

/**
 * Collects violations and prevents duplicate entries by key fingerprint.
 */
class ViolationSink {
private:
    std::vector<std::shared_ptr<Violation>> violations;
    std::unordered_set<std::string> seenKeys;

    std::string buildKey(const std::shared_ptr<Violation>& violation) const;

public:
    /**
     * Add one violation if unique.
     * @param violation Candidate violation.
     * @return True if inserted.
     */
    bool add(const std::shared_ptr<Violation>& violation);

    /**
     * Add many violations with deduplication.
     * @param newViolations Candidate set.
     * @return Number inserted.
     */
    int addAll(const std::vector<std::shared_ptr<Violation>>& newViolations);

    /**
     * Get collected violations.
     * @return Immutable violation list.
     */
    const std::vector<std::shared_ptr<Violation>>& getViolations() const;

    /**
     * Get number of collected violations.
     * @return Count value.
     */
    int size() const;
};

#endif
