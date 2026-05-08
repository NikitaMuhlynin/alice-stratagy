#pragma once

#include <string>

class InputError {
public:
    explicit InputError(std::string line);

    const std::string& line() const;

private:
    std::string line_;
};