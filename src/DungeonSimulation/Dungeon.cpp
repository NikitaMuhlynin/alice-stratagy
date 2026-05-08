#include "Dungeon.h"

#include <algorithm>
#include <utility>

Dungeon::Dungeon()
    : maxRoomId_(0),
      initialFood_(0) {}

Dungeon::Dungeon(
    int maxRoomId,
    int initialFood,
    std::string targetResource,
    std::unordered_map<int, Room> rooms
)
    : maxRoomId_(maxRoomId),
      initialFood_(initialFood),
      targetResource_(std::move(targetResource)),
      rooms_(std::move(rooms)) {
    resources_.doubleValueOf(targetResource_);
}

int Dungeon::maxRoomId() const {
    return maxRoomId_;
}

int Dungeon::initialFood() const {
    return initialFood_;
}

const ResourceCatalog& Dungeon::resources() const {
    return resources_;
}

const Room& Dungeon::room(int roomId) const {
    return rooms_.at(roomId);
}

Room& Dungeon::room(int roomId) {
    return rooms_.at(roomId);
}

std::vector<int> Dungeon::roomIds() const {
    std::vector<int> ids;
    ids.reserve(rooms_.size());

    for (const auto& entry : rooms_) {
        ids.push_back(entry.first);
    }

    std::sort(ids.begin(), ids.end());

    return ids;
}