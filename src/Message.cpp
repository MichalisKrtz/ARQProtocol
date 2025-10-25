#include "Message.h"

Message::Message(std::string data, uint32_t sequenceNumber)
    : data(std::move(data)), sequenceNumber(sequenceNumber), attempt(0)
{
}