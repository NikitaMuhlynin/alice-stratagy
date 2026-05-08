#pragma once

#include <vector>

#include "IBotStrategy.h"

class AliceStrategy : public IBotStrategy {
public:
    AliceStrategy();

    void run(IBotContext& bot) override;

private:
    void explore(IBotContext& bot) const;
    void returnToStart(IBotContext& bot) const;

    void collectBestResource(
        IBotContext& bot,
        int& spentFood,
        int foodLimit
    ) const;

    void collectExtraResourcesOnReturn(
        IBotContext& bot,
        const std::vector<int>& distanceToStart
    ) const;

    std::vector<int> pathToNextUnvisitedRoom(
        const IBotContext& bot
    ) const;

    std::vector<int> distancesToStartThroughVisitedRooms(
        const IBotContext& bot
    ) const;

    std::vector<int> restorePath(
        const std::vector<int>& parent,
        int finish
    ) const;
};