#pragma once

#include "ARQConnection.h"

#include <memory>

class Receiver
{
public:
    explicit Receiver(ARQConnection& conn);
    void receiveMessages() const;

private:
    ARQConnection& connection;
    bool isListening;
};
