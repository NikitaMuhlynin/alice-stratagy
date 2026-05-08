#pragma once

#include <string>
#include <unordered_map>
#include <vector>

class ResourceCatalog {
public:
    ResourceCatalog();

    bool contains(const std::string& resourceName) const;
    int valueOf(const std::string& resourceName) const;
    void doubleValueOf(const std::string& resourceName);

    const std::vector<std::string>& names() const;

private:
    std::vector<std::string> names_;
    std::unordered_map<std::string, int> values_;
};