#include <unity.h>
#include "app/RequestHandler.h"
#include "app/Compressor.h"
#include "app/EventLogger.h"
#include "LinkDouble.h"
#include "StorageDouble.h"

// The real EventLogger needs Arduino, so the native test uses a double.
namespace EventLogger {
    bool init(const char*, IRtc*) { return true; }
    void write(const char*) {}
}

const uint32_t T0 = 1794355200;   // 2026-11-16 00:00 UTC

void setUp() {}
void tearDown() {}

void fillStorage(StorageDouble& storage, int n) {
    for (int i = 0; i < n; i++) {
        storage.write(T0 + i * 60, 14.70f + i * 0.01f);
    }
}

void setRequest(LinkDouble& link, uint32_t from, uint32_t to, uint8_t step) {
    link.incoming = {
        (uint8_t)from, (uint8_t)(from >> 8), (uint8_t)(from >> 16), (uint8_t)(from >> 24),
        (uint8_t)to,   (uint8_t)(to >> 8),   (uint8_t)(to >> 16),   (uint8_t)(to >> 24),
        step
    };
}

uint32_t u32(const std::vector<uint8_t>& b, int i) {
    return b[i] | (b[i + 1] << 8) | (b[i + 2] << 16) | ((uint32_t)b[i + 3] << 24);
}

void test_answers_request() {
    LinkDouble link;
    StorageDouble storage;
    RequestHandler handler(link, storage);
    fillStorage(storage, 10);
    setRequest(link, T0, T0 + 9 * 60, 1);

    TEST_ASSERT_TRUE(handler.poll());
    TEST_ASSERT_EQUAL(1, link.sent.size());   // 10 values fit in one packet

    const std::vector<uint8_t>& reply = link.sent[0];
    TEST_ASSERT_EQUAL_UINT32(T0, u32(reply, 0));
    TEST_ASSERT_EQUAL(60, reply[4] | (reply[5] << 8));

    float out[10];
    int n = Compressor::decompress(reply.data() + 6, reply.size() - 6, out, 10);
    TEST_ASSERT_EQUAL(10, n);
    for (int i = 0; i < 10; i++) {
        TEST_ASSERT_FLOAT_WITHIN(0.005f, 14.70f + i * 0.01f, out[i]);
    }
}

void test_step_returns_fewer_values() {
    LinkDouble link;
    StorageDouble storage;
    RequestHandler handler(link, storage);
    fillStorage(storage, 10);
    setRequest(link, T0, T0 + 9 * 60, 2);

    TEST_ASSERT_TRUE(handler.poll());

    const std::vector<uint8_t>& reply = link.sent[0];
    TEST_ASSERT_EQUAL(120, reply[4] | (reply[5] << 8));

    float out[10];
    int n = Compressor::decompress(reply.data() + 6, reply.size() - 6, out, 10);
    TEST_ASSERT_EQUAL(5, n);
}

void test_large_request_is_split() {
    LinkDouble link;
    StorageDouble storage;
    RequestHandler handler(link, storage);
    fillStorage(storage, 240);
    setRequest(link, T0, T0 + 239 * 60, 1);

    TEST_ASSERT_TRUE(handler.poll());
    TEST_ASSERT_TRUE(link.sent.size() > 1);

    int total = 0;
    for (const std::vector<uint8_t>& packet : link.sent) {
        TEST_ASSERT_TRUE(packet.size() <= 128);
        // Tests that each packet's start time matches the time of its first value.
        TEST_ASSERT_EQUAL_UINT32(T0 + total * 60, u32(packet, 0));

        float out[240];
        total += Compressor::decompress(packet.data() + 6, packet.size() - 6, out, 240);
    }
    TEST_ASSERT_EQUAL(240, total);
}

void test_nothing_received() {
    LinkDouble link;
    StorageDouble storage;
    RequestHandler handler(link, storage);

    TEST_ASSERT_FALSE(handler.poll());
    TEST_ASSERT_TRUE(link.sent.empty());
}

void test_malformed_request_is_ignored() {
    LinkDouble link;
    StorageDouble storage;
    RequestHandler handler(link, storage);
    link.incoming = {1, 2, 3, 4, 5};

    TEST_ASSERT_FALSE(handler.poll());
    TEST_ASSERT_TRUE(link.sent.empty());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_answers_request);
    RUN_TEST(test_step_returns_fewer_values);
    RUN_TEST(test_large_request_is_split);
    RUN_TEST(test_nothing_received);
    RUN_TEST(test_malformed_request_is_ignored);
    return UNITY_END();
}