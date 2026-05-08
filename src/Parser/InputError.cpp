#include "InputError.h"

#include <utility>

InputError::InputError(std::string line)
    : line_(std::move(line)) {}

const std::string& InputError::line() const {
    return line_;
}