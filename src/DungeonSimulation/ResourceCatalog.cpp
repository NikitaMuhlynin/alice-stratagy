#include "ResourceCatalog.h"

#include <stdexcept>

ResourceCatalog::ResourceCatalog() {
    names_ = {"iron", "gold", "gems", "exp"};

    values_["iron"] = 7;
    values_["gold"] = 11;
    values_["gems"] = 23;
    values_["exp"] = 1;
}

bool ResourceCatalog::contains(const std::string& resourceName) const {
    return values_.find(resourceName) != values_.end();
}

int ResourceCatalog::valueOf(const std::string& resourceName) const {
    auto it = values_.find(resourceName);

    if (it == values_.end()) {
        throw std::logic_error("Unknown resource");
    }

    return it->second;
}

void ResourceCatalog::doubleValueOf(const std::string& resourceName) {
    auto it = values_.find(resourceName);

    if (it == values_.end()) {
        throw std::logic_error("Unknown resource");
    }

    it->second *= 2;
}

const std::vector<std::string>& ResourceCatalog::names() const {
    return names_;
}