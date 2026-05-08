#include "DungeonParser.h"

#include "InputError.h"
#include "ResourceCatalog.h"

#include <cctype>
#include <fstream>
#include <queue>
#include <set>
#include <sstream>
#include <unordered_set>

DungeonParser::DungeonParser() = default;

Dungeon DungeonParser::parseFile(const std::string& fileName) const {
    std::ifstream input(fileName);

    if (!input.is_open()) {
        throw InputError("cannot open input file");
    }

    ResourceCatalog baseResources;

    std::string line;

    if (!std::getline(input, line)) {
        throw InputError("");
    }

    normalizeLine(line);

    std::vector<std::string> firstLine = splitBySpaces(line);

    int maxRoomId = -1;

    if (
        firstLine.size() != 1 ||
        !parseInteger(firstLine[0], 1, 255, maxRoomId)
    ) {
        throw InputError(line);
    }

    std::unordered_map<int, Room> rooms;
    std::unordered_set<int> usedRoomIds;

    for (int i = 0; i <= maxRoomId; ++i) {
        if (!std::getline(input, line)) {
            throw InputError("");
        }

        normalizeLine(line);

        const std::string sourceLine = line;
        const std::vector<std::string> tokens = splitBySpaces(line);

        if (tokens.empty()) {
            throw InputError(sourceLine);
        }

        int roomId = -1;

        if (!parseInteger(tokens[0], 0, maxRoomId, roomId)) {
            throw InputError(sourceLine);
        }

        if (usedRoomIds.find(roomId) != usedRoomIds.end()) {
            throw InputError(sourceLine);
        }

        usedRoomIds.insert(roomId);

        const bool shortStartRoomLine = roomId == 0 && tokens.size() == 2;

        if (tokens.size() != 6 && !shortStartRoomLine) {
            throw InputError(sourceLine);
        }

        std::vector<int> neighbours = parseNeighbours(
            tokens[1],
            maxRoomId,
            roomId,
            sourceLine
        );

        std::unordered_map<std::string, ResourceState> resources;

        for (const std::string& resourceName : baseResources.names()) {
            resources[resourceName] = ResourceState{0, false};
        }

        if (!shortStartRoomLine) {
            const std::vector<std::string>& resourceNames =
                baseResources.names();

            for (
                std::size_t resourceIndex = 0;
                resourceIndex < resourceNames.size();
                ++resourceIndex
            ) {
                int amount = -1;

                if (!parseInteger(
                    tokens[2 + resourceIndex],
                    0,
                    255,
                    amount
                )) {
                    throw InputError(sourceLine);
                }

                resources[resourceNames[resourceIndex]] = ResourceState{amount, false};
            }
        }

        if (roomId == 0) {
            for (const std::string& resourceName : baseResources.names()) {
                if (resources[resourceName].amount != 0) {
                    throw InputError(sourceLine);
                }
            }
        }

        rooms.emplace(
            roomId,
            Room(roomId, neighbours, resources, sourceLine)
        );
    }

    for (int roomId = 0; roomId <= maxRoomId; ++roomId) {
        if (rooms.find(roomId) == rooms.end()) {
            throw InputError(firstLine[0]);
        }
    }

    if (!std::getline(input, line)) {
        throw InputError("");
    }

    normalizeLine(line);

    const std::string targetLine = line;
    const std::vector<std::string> targetTokens = splitBySpaces(line);

    int food = -1;

    if (
        targetTokens.size() != 2 ||
        !parseInteger(targetTokens[0], 2, 255, food)
    ) {
        throw InputError(targetLine);
    }

    const std::string targetResource = targetTokens[1];

    if (!baseResources.contains(targetResource)) {
        throw InputError(targetLine);
    }

    while (std::getline(input, line)) {
        normalizeLine(line);

        if (!splitBySpaces(line).empty()) {
            throw InputError(line);
        }
    }

    makeGraphUndirected(maxRoomId, rooms);
    checkConnectivity(maxRoomId, rooms);

    return Dungeon(maxRoomId, food, targetResource, rooms);
}

void DungeonParser::normalizeLine(std::string& line) const {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}

std::vector<std::string> DungeonParser::splitBySpaces(
    const std::string& line
) const {
    std::istringstream stream(line);

    std::vector<std::string> result;
    std::string token;

    while (stream >> token) {
        result.push_back(token);
    }

    return result;
}

bool DungeonParser::parseInteger(
    const std::string& text,
    int minValue,
    int maxValue,
    int& result
) const {
    if (text.empty()) {
        return false;
    }

    int value = 0;

    for (char symbol : text) {
        if (!std::isdigit(static_cast<unsigned char>(symbol))) {
            return false;
        }

        value = value * 10 + (symbol - '0');

        if (value > maxValue) {
            return false;
        }
    }

    if (value < minValue || value > maxValue) {
        return false;
    }

    result = value;
    return true;
}

std::vector<int> DungeonParser::parseNeighbours(
    const std::string& text,
    int maxRoomId,
    int currentRoomId,
    const std::string& sourceLine
) const {
    if (text.empty()) {
        throw InputError(sourceLine);
    }

    std::set<int> neighbours;
    std::size_t start = 0;

    while (start <= text.size()) {
        const std::size_t comma = text.find(',', start);

        std::string part;

        if (comma == std::string::npos) {
            part = text.substr(start);
        } else {
            part = text.substr(start, comma - start);
        }

        if (part.empty()) {
            throw InputError(sourceLine);
        }

        int neighbour = -1;

        if (!parseInteger(part, 0, maxRoomId, neighbour)) {
            throw InputError(sourceLine);
        }

        if (neighbour == currentRoomId) {
            throw InputError(sourceLine);
        }

        if (neighbours.find(neighbour) != neighbours.end()) {
            throw InputError(sourceLine);
        }

        neighbours.insert(neighbour);

        if (comma == std::string::npos) {
            break;
        }

        start = comma + 1;
    }

    return std::vector<int>(neighbours.begin(), neighbours.end());
}

void DungeonParser::makeGraphUndirected(
    int maxRoomId,
    std::unordered_map<int, Room>& rooms
) const {
    std::vector<std::set<int>> graph(maxRoomId + 1);

    for (int roomId = 0; roomId <= maxRoomId; ++roomId) {
        const Room& room = rooms.at(roomId);

        for (int neighbour : room.neighbours()) {
            graph[roomId].insert(neighbour);
            graph[neighbour].insert(roomId);
        }
    }

    for (int roomId = 0; roomId <= maxRoomId; ++roomId) {
        rooms.at(roomId).setNeighbours(
            std::vector<int>(
                graph[roomId].begin(),
                graph[roomId].end()
            )
        );
    }
}

void DungeonParser::checkConnectivity(
    int maxRoomId,
    const std::unordered_map<int, Room>& rooms
) const {
    std::vector<bool> visited(maxRoomId + 1, false);
    std::queue<int> queue;

    visited[0] = true;
    queue.push(0);

    while (!queue.empty()) {
        const int roomId = queue.front();
        queue.pop();

        for (int neighbour : rooms.at(roomId).neighbours()) {
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                queue.push(neighbour);
            }
        }
    }

    for (int roomId = 0; roomId <= maxRoomId; ++roomId) {
        if (!visited[roomId]) {
            throw InputError(rooms.at(roomId).sourceLine());
        }
    }
}