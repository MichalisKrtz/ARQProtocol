#include <condition_variable>
#include <vector>

#include "src/ARQConnection.h"
#include "src/Contants.h"
#include "src/Receiver.h"
#include "src/Sender.h"

int main()
{
    std::vector<std::string> data;
    data.reserve(6);
    data.emplace_back("Zero");
    data.emplace_back("One");
    data.emplace_back("Two");
    data.emplace_back("Three");
    data.emplace_back("Four");
    data.emplace_back(END_MESSAGE);

    ARQConnection connection;
    Sender sender(connection);
    Receiver receiver(connection);

    std::thread receiverThread(&Receiver::receiveMessages, &receiver);
    std::thread senderThread(&Sender::sendMessages, &sender, data);

    senderThread.join();
    receiverThread.join();

    return 0;
}
