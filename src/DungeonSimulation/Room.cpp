#include "DungeonSimulation/Room.h"

#include "DungeonSimulation/ResourceCatalog.h"

#include <algorithm>
#include <utility>

Room::Room()
    : id_(-1),
      collectCount_(0) {}

Room::Room(
    int id,
    std::vector<int> neighbours,
    std::unordered_map<std::string, ResourceState> resources,
    std::string sourceLine
)
    : id_(id),
      neighbours_(std::move(neighbours)),
      resources_(std::move(resources)),
      collectCount_(0),
      sourceLine_(std::move(sourceLine)) {
    std::sort(neighbours_.begin(), neighbours_.end());
}

int Room::id() const {
    return id_;
}

const std::vector<int>& Room::neighbours() const {
    return neighbours_;
}

void Room::setNeighbours(std::vector<int> neighbours) {
    neighbours_ = std::move(neighbours);
    std::sort(neighbours_.begin(), neighbours_.end());
}

const std::string& Room::sourceLine() const {
    return sourceLine_;
}

int Room::amountOf(const std::string& resourceName) const {
    const auto it = resources_.find(resourceName);

    if (it == resources_.end()) {
        return 0;
    }

    return it->second.amount;
}

bool Room::isCollected(const std::string& resourceName) const {
    const auto it = resources_.find(resourceName);

    if (it == resources_.end()) {
        return false;
    }

    return it->second.collected;
}

bool Room::hasAvailableResource(const std::string& resourceName) const {
    return amountOf(resourceName) > 0 && !isCollected(resourceName);
}

int Room::collectCost() const {
    if (collectCount_ == 0) {
        return 0;
    }

    return 1;
}

int Room::collect(const std::string& resourceName) {
    auto it = resources_.find(resourceName);

    if (it == resources_.end()) {
        return 0;
    }

    if (it->second.amount == 0 || it->second.collected) {
        return 0;
    }

    it->second.collected = true;
    ++collectCount_;

    return it->second.amount;
}

std::optional<std::string> Room::bestResource(
    const ResourceCatalog& catalog
) const {
    std::optional<std::string> bestResource;
    int bestValue = -1;

    for (const std::string& resourceName : catalog.names()) {
        if (!hasAvailableResource(resourceName)) {
            continue;
        }

        const int currentValue = catalog.valueOf(resourceName);

        if (currentValue > bestValue) {
            bestValue = currentValue;
            bestResource = resourceName;
        }
    }

    return bestResource;
}