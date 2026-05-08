#include "Room.h"

#include "ResourceCatalog.h"

#include <algorithm>
#include <utility>

Room::Room()
    : id_(-1),
      collectCount_(0) {}

Room::Room(
    int id,
    std::vector<int> neighbours,
    std::unordered_map<std::string, int> resources,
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
    auto it = resources_.find(resourceName);

    if (it == resources_.end()) {
        return 0;
    }

    return it->second;
}

bool Room::isCollected(const std::string& resourceName) const {
    return collectedResources_.find(resourceName) != collectedResources_.end();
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
    if (!hasAvailableResource(resourceName)) {
        return 0;
    }

    collectedResources_.insert(resourceName);
    ++collectCount_;

    return amountOf(resourceName);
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

        int currentValue = catalog.valueOf(resourceName);

        if (currentValue > bestValue) {
            bestValue = currentValue;
            bestResource = resourceName;
        }
    }

    return bestResource;
}