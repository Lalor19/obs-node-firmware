#include <unity.h>
#include "protocol/PressureParser.h"
#include "EventLoggerDouble.h"

void setUp() {}
void tearDown() {}

void test_valid_reply() {
    std::optional<float> p = parsePressure("*000114.7341\r", 1);
    TEST_ASSERT_TRUE(p.has_value());
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 14.7341f, *p);
}

void test_reply_from_other_unit() {
    TEST_ASSERT_FALSE(parsePressure("*000214.7341", 1).has_value());
}

void test_no_number() {
    TEST_ASSERT_FALSE(parsePressure("*0001", 1).has_value());
}

void test_garbage() {
    TEST_ASSERT_FALSE(parsePressure("hello", 1).has_value());
    TEST_ASSERT_FALSE(parsePressure("", 1).has_value());
    TEST_ASSERT_FALSE(parsePressure("*000114.73xx", 1).has_value());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_valid_reply);
    RUN_TEST(test_reply_from_other_unit);
    RUN_TEST(test_no_number);
    RUN_TEST(test_garbage);
    return UNITY_END();
}