#pragma once

class IBotContext;

class IBotStrategy {
public:
    virtual ~IBotStrategy() = default;

    virtual void run(IBotContext& bot) = 0;
};