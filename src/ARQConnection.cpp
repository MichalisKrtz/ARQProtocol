#include "ARQConnection.h"
#include "Contants.h"

void ARQConnection::sendMessage(const Message& message)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(WORKER_WORK_DURATION));
    {
        std::lock_guard<std::mutex> lock(msgMtx);
        currentMessage = message;
    }
    msgCondition.notify_one();
}

void ARQConnection::sendAcknowledgement(const Acknowledgement& acknowledgement)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(RECEIVER_WORK_DURATION));
    {
        std::lock_guard<std::mutex> lock(ackMtx);
        currentAcknowledgement = acknowledgement;
    }
    ackCondition.notify_one();
}

std::optional<Message> ARQConnection::waitForMessage()
{
    std::unique_lock<std::mutex> lock(msgMtx);
    msgCondition.wait(lock,
                      [&]() { return hasMessage(); });
    std::optional<Message> msg = currentMessage;
    currentMessage.reset();
    return msg;
}

std::optional<Acknowledgement> ARQConnection::waitForAcknowledgement()
{
    std::optional<Acknowledgement> ack;
    std::unique_lock<std::mutex> lock(ackMtx);
    bool gotAcknowledgement = ackCondition.wait_for(lock, std::chrono::milliseconds(TIMEOUT_DURATION),
                                                    [&]
                                                    {
                                                        return hasAcknowledgement();
                                                    });
    if (!gotAcknowledgement)
    {
        return ack;
    }

    ack = currentAcknowledgement;
    currentAcknowledgement.reset();
    return ack;
}


bool ARQConnection::hasMessage() const
{
    return currentMessage.has_value();
}

bool ARQConnection::hasAcknowledgement() const
{
    return currentAcknowledgement.has_value();
}
