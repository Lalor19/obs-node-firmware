#pragma once
#include <stdint.h>
#include "interfaces/ILink.h"
#include "interfaces/IStorage.h"

/** @brief Answers data requests.
 *  Request: from (4 bytes), ti (4 bytes), step (1 byte).
 *  Reply: start time (4 bytes), interval in seconds (2 bytes), compressed readings.
 */
class RequestHandler {
public:
    RequestHandler(ILink& link, IStorage& storage) : link(link), storage(storage) {}

    /** @brief Checks for a request and answers it.
     *  @return True if a request was answered.
     */
    bool poll();

    static const int REQUEST_LEN = 9;
    static const int REPLY_HEADER_LEN = 6;
    static const int MAX_REPLY = 128;   // One ahoi packet payload.
    static const int MAX_VALUES = 240;  // 4 hours of readings per request ~2-4 packets.
private:
    ILink& link;
    IStorage& storage;
};