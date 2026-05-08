#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "Dungeon.h"
#include "Room.h"

class DungeonParser {
public:
    DungeonParser();

    Dungeon parseFile(const std::string& fileName) const;

private:
    void normalizeLine(std::string& line) const;

    std::vector<std::string> splitBySpaces(
        const std::string& line
    ) const;

    bool parseInteger(
        const std::string& text,
        int minValue,
        int maxValue,
        int& result
    ) const;

    std::vector<int> parseNeighbours(
        const std::string& text,
        int maxRoomId,
        int currentRoomId,
        const std::string& sourceLine
    ) const;

    void makeGraphUndirected(
        int maxRoomId,
        std::unordered_map<int, Room>& rooms
    ) const;

    void checkConnectivity(
        int maxRoomId,
        const std::unordered_map<int, Room>& rooms
    ) const;
};