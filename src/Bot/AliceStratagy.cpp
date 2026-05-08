#include "AliceStrategy.h"

#include "IBotContext.h"

#include <algorithm>
#include <optional>
#include <queue>
#include <utility>

AliceStrategy::AliceStrategy() = default;

void AliceStrategy::run(IBotContext& bot) {
    explore(bot);
    returnToStart(bot);
}

void AliceStrategy::explore(IBotContext& bot) const {
    const int explorationLimit = bot.initialFood() / 2;
    int spentFood = 0;

    while (spentFood < explorationLimit) {
        const std::vector<int> path = pathToNextUnvisitedRoom(bot);

        if (path.size() < 2) {
            break;
        }

        if (bot.remainingFood() <= 0) {
            break;
        }

        if (spentFood + 1 > explorationLimit) {
            break;
        }

        bot.goTo(path[1]);
        ++spentFood;

        collectBestResource(bot, spentFood, explorationLimit);
    }
}

void AliceStrategy::collectBestResource(
    IBotContext& bot,
    int& spentFood,
    int foodLimit
) const {
    const std::optional<std::string> resource =
        bot.bestResourceInCurrentRoom();

    if (!resource.has_value()) {
        return;
    }

    const int cost = bot.collectCostInCurrentRoom();

    if (bot.remainingFood() < cost) {
        return;
    }

    if (spentFood + cost > foodLimit) {
        return;
    }

    bot.collect(resource.value());
    spentFood += cost;
}

void AliceStrategy::returnToStart(IBotContext& bot) const {
    const std::vector<int> distanceToStart =
        distancesToStartThroughVisitedRooms(bot);

    while (bot.currentRoomId() != 0) {
        collectExtraResourcesOnReturn(bot, distanceToStart);

        const int currentRoom = bot.currentRoomId();
        int nextRoom = -1;

        for (int neighbour : bot.neighboursOf(currentRoom)) {
            const bool visited = bot.wasVisited(neighbour);

            const bool closerToStart =
                distanceToStart[neighbour] ==
                distanceToStart[currentRoom] - 1;

            if (visited && closerToStart) {
                nextRoom = neighbour;
                break;
            }
        }

        if (nextRoom == -1 || bot.remainingFood() <= 0) {
            break;
        }

        bot.goTo(nextRoom);
    }
}

void AliceStrategy::collectExtraResourcesOnReturn(
    IBotContext& bot,
    const std::vector<int>& distanceToStart
) const {
    while (bot.currentRoomId() != 0) {
        const int requiredFoodToReturn =
            distanceToStart[bot.currentRoomId()];

        const int extraFood =
            bot.remainingFood() - requiredFoodToReturn;

        if (extraFood <= 0) {
            break;
        }

        const std::optional<std::string> resource =
            bot.bestResourceInCurrentRoom();

        if (!resource.has_value()) {
            break;
        }

        const int cost = bot.collectCostInCurrentRoom();

        if (cost > extraFood || cost > bot.remainingFood()) {
            break;
        }

        bot.collect(resource.value());
    }
}

std::vector<int> AliceStrategy::pathToNextUnvisitedRoom(
    const IBotContext& bot
) const {
    const int maxRoomId = bot.maxRoomId();

    std::vector<int> distance(maxRoomId + 1, -1);
    std::vector<int> parent(maxRoomId + 1, -1);

    std::queue<int> queue;

    distance[bot.currentRoomId()] = 0;
    queue.push(bot.currentRoomId());

    while (!queue.empty()) {
        const int room = queue.front();
        queue.pop();

        for (int neighbour : bot.neighboursOf(room)) {
            if (!bot.wasVisited(neighbour)) {
                continue;
            }

            if (distance[neighbour] != -1) {
                continue;
            }

            distance[neighbour] = distance[room] + 1;
            parent[neighbour] = room;
            queue.push(neighbour);
        }
    }

    int bestDistance = 1'000'000;
    int bestTargetRoom = 1'000'000;

    std::vector<int> bestPath;

    for (int room = 0; room <= maxRoomId; ++room) {
        if (distance[room] == -1) {
            continue;
        }

        for (int neighbour : bot.neighboursOf(room)) {
            if (bot.wasVisited(neighbour)) {
                continue;
            }

            const int candidateDistance = distance[room] + 1;

            std::vector<int> candidatePath = restorePath(parent, room);
            candidatePath.push_back(neighbour);

            const bool betterByDistance =
                candidateDistance < bestDistance;

            const bool betterByTarget =
                candidateDistance == bestDistance &&
                neighbour < bestTargetRoom;

            const bool betterByPath =
                candidateDistance == bestDistance &&
                neighbour == bestTargetRoom &&
                candidatePath < bestPath;

            if (betterByDistance || betterByTarget || betterByPath) {
                bestDistance = candidateDistance;
                bestTargetRoom = neighbour;
                bestPath = std::move(candidatePath);
            }
        }
    }

    return bestPath;
}

std::vector<int> AliceStrategy::distancesToStartThroughVisitedRooms(
    const IBotContext& bot
) const {
    const int maxRoomId = bot.maxRoomId();

    std::vector<int> distance(maxRoomId + 1, -1);
    std::queue<int> queue;

    distance[0] = 0;
    queue.push(0);

    while (!queue.empty()) {
        const int room = queue.front();
        queue.pop();

        for (int neighbour : bot.neighboursOf(room)) {
            if (!bot.wasVisited(neighbour)) {
                continue;
            }

            if (distance[neighbour] != -1) {
                continue;
            }

            distance[neighbour] = distance[room] + 1;
            queue.push(neighbour);
        }
    }

    return distance;
}

std::vector<int> AliceStrategy::restorePath(
    const std::vector<int>& parent,
    int finish
) const {
    std::vector<int> path;

    for (int room = finish; room != -1; room = parent[room]) {
        path.push_back(room);
    }

    std::reverse(path.begin(), path.end());

    return path;
}