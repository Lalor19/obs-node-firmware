#include <unity.h>
#include <stdio.h>
#include "app/Compressor.h"
#include "EventLoggerDouble.h"

void setUp() {}
void tearDown() {}

void test_round_trip_within_tolerance() {
    float in[] = {14.7341f, 14.7352f, 14.7298f, 14.7410f, -999.99f, 14.7405f};
    uint8_t bytes[64];
    float out[6];

    int nBytes = Compressor::compress(in, 6, bytes, sizeof(bytes));
    int nValues = Compressor::decompress(bytes, nBytes, out, 6);

    TEST_ASSERT_EQUAL(6, nValues);
    for (int i = 0; i < 6; i++) {
        TEST_ASSERT_FLOAT_WITHIN(0.005f, in[i], out[i]);
    }
}

void test_small_changes_take_one_byte() {
    float in[100];
    for (int i = 0; i < 100; i++) {
        in[i] = 14.73f + (i % 3) * 0.01f;   // Small steps.
    }
    uint8_t bytes[400];

    int nBytes = Compressor::compress(in, 100, bytes, sizeof(bytes));

    // First value takes a few bytes, the other 99 one byte each.
    TEST_ASSERT_TRUE(nBytes <= 99 + 3);
    printf("compression ratio: %.1f\n", (100 * 4.0f) / nBytes);
}

void test_output_too_small() {
    float in[] = {14.73f, 14.74f};
    uint8_t bytes[1];
    TEST_ASSERT_EQUAL(-1, Compressor::compress(in, 2, bytes, sizeof(bytes)));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_round_trip_within_tolerance);
    RUN_TEST(test_small_changes_take_one_byte);
    RUN_TEST(test_output_too_small);
    return UNITY_END();
}