#pragma once

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

class ResourceCatalog;

struct ResourceState {
    int amount = 0;
    bool collected = false;
};

class Room {
public:
    Room();

    Room(
        int id,
        std::vector<int> neighbours,
        std::unordered_map<std::string, ResourceState> resources,
        std::string sourceLine
    );

    int id() const;

    const std::vector<int>& neighbours() const;
    void setNeighbours(std::vector<int> neighbours);

    const std::string& sourceLine() const;

    int amountOf(const std::string& resourceName) const;
    bool isCollected(const std::string& resourceName) const;
    bool hasAvailableResource(const std::string& resourceName) const;

    int collectCost() const;
    int collect(const std::string& resourceName);

    std::optional<std::string> bestResource(
        const ResourceCatalog& catalog
    ) const;

private:
    int id_;

    std::vector<int> neighbours_;

    std::unordered_map<std::string, ResourceState> resources_;

    int collectCount_;

    std::string sourceLine_;
};