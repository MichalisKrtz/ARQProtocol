# ARQProtocol

A simulation of an **Automatic Repeat reQuest (ARQ)** communication protocol implemented in **C++20**.

This demonstrates:
- Thread synchronization with `std::mutex` and `std::condition_variable`
- Safe message passing between threads
- Timeout handling using `std::optional`
- Clean class design, separation of concerns, and modern C++ idioms

---

## How it works

This small simulation models a **Sender** and a **Receiver** communicating through an in-memory `ARQConnection`.

1. The sender sends a sequence of messages (each with a sequence number).
2. The receiver acknowledges messages in order.
3. If the sender doesn’t receive an ACK in time, it resends the same message.
4. The process continues until the `"___END___"` message.

---

## Build Instructions

```bash
git clone git@github.com:MichalisKrtz/ARQProtocol.git
cd ARQProtocol
mkdir build && cd build
cmake ..
make
```