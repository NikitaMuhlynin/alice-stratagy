#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "ResourceCatalog.h"
#include "Room.h"

class Dungeon {
public:
    Dungeon();

    Dungeon(
        int maxRoomId,
        int initialFood,
        std::string targetResource,
        std::unordered_map<int, Room> rooms
    );

    int maxRoomId() const;
    int initialFood() const;

    const ResourceCatalog& resources() const;

    const Room& room(int roomId) const;
    Room& room(int roomId);

    std::vector<int> roomIds() const;

private:
    int maxRoomId_;
    int initialFood_;

    std::string targetResource_;

    ResourceCatalog resources_;
    std::unordered_map<int, Room> rooms_;
};