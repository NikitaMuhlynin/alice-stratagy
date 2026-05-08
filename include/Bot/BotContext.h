#pragma once

#include <iosfwd>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Dungeon.h"
#include "IBotContext.h"

class BotContext : public IBotContext {
public:
    BotContext(Dungeon dungeon, std::ostream& output);

    int maxRoomId() const override;
    int currentRoomId() const override;
    int initialFood() const override;
    int remainingFood() const override;

    bool wasVisited(int roomId) const override;
    std::vector<int> neighboursOf(int roomId) const override;

    std::optional<std::string> bestResourceInCurrentRoom() const override;
    int collectCostInCurrentRoom() const override;

    void goTo(int roomId) override;
    void collect(const std::string& resourceName) override;

    void printResult();

private:
    void printState();

private:
    Dungeon dungeon_;

    int currentRoomId_;
    int initialFood_;
    int remainingFood_;

    std::unordered_set<int> visitedRooms_;
    std::unordered_map<std::string, int> inventory_;

    std::ostream& output_;
};