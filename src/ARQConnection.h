#pragma once
#include <condition_variable>
#include <mutex>
#include <optional>

#include "Acknowledgement.h"
#include "Message.h"

class ARQConnection
{
public:
    void sendMessage(const Message& message);
    void sendAcknowledgement(const Acknowledgement& acknowledgement);

    std::optional<Message> waitForMessage();
    std::optional<Acknowledgement> waitForAcknowledgement();

private:
    std::mutex msgMtx;
    std::condition_variable msgCondition;
    std::optional<Message> currentMessage;
    std::mutex ackMtx;
    std::condition_variable ackCondition;
    std::optional<Acknowledgement> currentAcknowledgement;

    [[nodiscard]] bool hasMessage() const;
    [[nodiscard]] bool hasAcknowledgement() const;
};
