#pragma once

#include <string>
#include <chrono>

// Message constants
inline const std::string END_MESSAGE = "___END___";

// Timing constants
inline constexpr auto WORKER_WORK_DURATION = std::chrono::milliseconds(1000);
inline constexpr auto RECEIVER_WORK_DURATION = std::chrono::milliseconds(1050);
inline constexpr auto TIMEOUT_DURATION = std::chrono::milliseconds(1000);
