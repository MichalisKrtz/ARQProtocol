#pragma once

#include <cstdint>

struct Acknowledgement
{
    uint32_t sequenceNumber;
    mutable int forAttempt;

    explicit Acknowledgement(uint32_t sequenceNumber);
};
