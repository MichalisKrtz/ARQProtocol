#include <iostream>

#include "Sender.h"
#include "Contants.h"

Sender::Sender(ARQConnection& connection)
    : connection(connection)
{
}

void Sender::sendMessages(const std::vector<std::string>& data) const {
    std::vector<Message> messages;
    messages.reserve(data.size());
    for (int i = 0; i < data.size(); ++i)
    {
        messages.emplace_back(data[i], i);
    }

    uint32_t expectedSequenceNumber = 1u;
    uint32_t messageIndex = 0u;
    while (messageIndex < messages.size())
    {
        ++messages[messageIndex].attempt;
        connection.sendMessage(messages[messageIndex]);
        std::cout << "[Sender] Sent message n." << messageIndex << ", attempt: " << messages[messageIndex].attempt << std::endl;

        if (messages[messageIndex].data == END_MESSAGE)
        {
            std::cout << "Closing Sender thread..." << std::endl;
            break;
        }

        std::optional<Acknowledgement> ack = connection.waitForAcknowledgement();
        if (!ack.has_value())
        {
            std::cout << "[Sender] Acknowledgement not received." << std::endl;
            continue;
        }

        if (expectedSequenceNumber != ack->sequenceNumber)
        {
            std::cout << "[Sender] Received Acknowledgement n." << ack->sequenceNumber << ", for attempt: " << ack->forAttempt << std::endl;
            std::cout << "[Sender] Wrong sequence number." << std::endl;
            continue;
        }

        std::cout << "[Sender] Received Acknowledgement n." << ack->sequenceNumber << ", for attempt: " << ack->forAttempt << std::endl;
        messageIndex = ack.value().sequenceNumber;
        expectedSequenceNumber++;
    }
}
