#include "BotContext.h"

#include <ostream>
#include <utility>

BotContext::BotContext(Dungeon dungeon, std::ostream& output)
    : dungeon_(std::move(dungeon)),
      currentRoomId_(0),
      initialFood_(dungeon_.initialFood()),
      remainingFood_(dungeon_.initialFood()),
      output_(output) {
    visitedRooms_.insert(0);

    for (const std::string& resourceName : dungeon_.resources().names()) {
        inventory_[resourceName] = 0;
    }
}

int BotContext::maxRoomId() const {
    return dungeon_.maxRoomId();
}

int BotContext::currentRoomId() const {
    return currentRoomId_;
}

int BotContext::initialFood() const {
    return initialFood_;
}

int BotContext::remainingFood() const {
    return remainingFood_;
}

bool BotContext::wasVisited(int roomId) const {
    return visitedRooms_.find(roomId) != visitedRooms_.end();
}

std::vector<int> BotContext::neighboursOf(int roomId) const {
    return dungeon_.room(roomId).neighbours();
}

std::optional<std::string> BotContext::bestResourceInCurrentRoom() const {
    return dungeon_.room(currentRoomId_).bestResource(dungeon_.resources());
}

int BotContext::collectCostInCurrentRoom() const {
    return dungeon_.room(currentRoomId_).collectCost();
}

void BotContext::goTo(int roomId) {
    --remainingFood_;

    currentRoomId_ = roomId;
    visitedRooms_.insert(roomId);

    output_ << "go " << roomId << '\n';

    if (roomId != 0) {
        printState();
    }
}

void BotContext::collect(const std::string& resourceName) {
    Room& room = dungeon_.room(currentRoomId_);

    const int cost = room.collectCost();

    if (cost > remainingFood_) {
        return;
    }

    const int amount = room.collect(resourceName);

    if (amount == 0) {
        return;
    }

    remainingFood_ -= cost;
    inventory_[resourceName] += amount;

    output_ << "collect " << resourceName << '\n';

    if (currentRoomId_ != 0) {
        printState();
    }
}

void BotContext::printState() {
    const Room& room = dungeon_.room(currentRoomId_);

    output_ << "state " << currentRoomId_;

    for (const std::string& resourceName : dungeon_.resources().names()) {
        if (room.isCollected(resourceName)) {
            output_ << " _";
        } else {
            output_ << ' ' << room.amountOf(resourceName);
        }
    }

    output_ << '\n';
}

void BotContext::printResult() {
    long long totalValue = 0;

    for (const std::string& resourceName : dungeon_.resources().names()) {
        totalValue += static_cast<long long>(inventory_[resourceName])
            * dungeon_.resources().valueOf(resourceName);
    }

    output_ << "result";

    for (const std::string& resourceName : dungeon_.resources().names()) {
        output_ << ' ' << inventory_[resourceName];
    }

    output_ << ' ' << totalValue << '\n';
}