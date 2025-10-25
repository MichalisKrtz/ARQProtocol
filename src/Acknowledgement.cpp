#include "Acknowledgement.h"

Acknowledgement::Acknowledgement(uint32_t sequenceNumber)
    : sequenceNumber(sequenceNumber), forAttempt(0)
{
}