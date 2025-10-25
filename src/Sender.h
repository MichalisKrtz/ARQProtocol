#pragma once

#include "ARQConnection.h"

#include <vector>
#include <string>

class Sender
{
public:
    explicit Sender(ARQConnection& connection);
    void sendMessages(const std::vector<std::string>& data) const;

private:
    ARQConnection& connection;
};
