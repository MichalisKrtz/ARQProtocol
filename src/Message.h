#pragma once

#include <cstdint>
#include <string>

struct Message
{
    std::string data;
    uint32_t sequenceNumber;
    mutable int attempt;

    Message(std::string data, uint32_t sequenceNumber);
};
