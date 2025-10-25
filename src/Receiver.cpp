#include <iostream>

#include "Receiver.h"
#include "Contants.h"

Receiver::Receiver(ARQConnection& connection)
    : connection(connection), isListening(true)
{
}

void Receiver::receiveMessages() const
{
    uint32_t expectedSequenceNumber = 0u;
    std::optional<Acknowledgement> lastAck;
    while (true)
    {
        std::optional<Message> msg = connection.waitForMessage();
        if (!msg.has_value())
        {
            std::cout << "No message received" << std::endl;
            continue;
        }

        if (msg->data == END_MESSAGE)
        {
            std::cout << "Closing Receiver thread..." << std::endl;
            break;
        }

        std::cout << "[Receiver] Got message: n." << msg->sequenceNumber << ", attempt: " << msg->attempt << std::endl;
        if (msg->sequenceNumber != expectedSequenceNumber)
        {
            std::cout << "[Receiver] Wrong sequence number." << std::endl;
            if (!lastAck.has_value())
            {
                std::cout << "[Receiver] No valid ACK to resend yet." << std::endl;
                continue;
            }
            std::cout << "[Receiver] Resending last ACK" << std::endl;
            connection.sendAcknowledgement(lastAck.value());
            continue;
        }
        expectedSequenceNumber = msg->sequenceNumber + 1;
        Acknowledgement ack(expectedSequenceNumber);
        ack.forAttempt = msg->attempt;
        lastAck = ack;
        connection.sendAcknowledgement(ack);
        std::cout << "[Receiver] Sent acknowledgement: n." << ack.sequenceNumber << ", for attempt: " << ack.forAttempt << std::endl;
    }
}