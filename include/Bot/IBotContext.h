#pragma once

#include <optional>
#include <string>
#include <vector>

class IBotContext {
public:
    virtual ~IBotContext() = default;

    virtual int maxRoomId() const = 0;
    virtual int currentRoomId() const = 0;
    virtual int initialFood() const = 0;
    virtual int remainingFood() const = 0;

    virtual bool wasVisited(int roomId) const = 0;
    virtual std::vector<int> neighboursOf(int roomId) const = 0;

    virtual std::optional<std::string> bestResourceInCurrentRoom() const = 0;
    virtual int collectCostInCurrentRoom() const = 0;

    virtual void goTo(int roomId) = 0;
    virtual void collect(const std::string& resourceName) = 0;
};