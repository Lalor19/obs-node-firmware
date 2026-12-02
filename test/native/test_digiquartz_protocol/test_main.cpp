#include <unity.h>
#include "protocol/DigiquartzProtocol.h"
#include "EventLoggerDouble.h"

void setUp() {}
void tearDown() {}

void test_valid_reply() {
    std::optional<float> p = DigiquartzProtocol::parseReply("*000114.7341\r");
    TEST_ASSERT_TRUE(p.has_value());
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 14.7341f, *p);
}

void test_reply_from_other_unit() {
    TEST_ASSERT_FALSE(DigiquartzProtocol::parseReply("*000214.7341").has_value());
}

void test_no_number() {
    TEST_ASSERT_FALSE(DigiquartzProtocol::parseReply("*0001").has_value());
}

void test_garbage() {
    TEST_ASSERT_FALSE(DigiquartzProtocol::parseReply("hello").has_value());
    TEST_ASSERT_FALSE(DigiquartzProtocol::parseReply("").has_value());
    TEST_ASSERT_FALSE(DigiquartzProtocol::parseReply("*000114.73xx").has_value());
}

void test_echoed_command_is_rejected() {
    TEST_ASSERT_FALSE(DigiquartzProtocol::parseReply("*0100P3\r").has_value());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_valid_reply);
    RUN_TEST(test_reply_from_other_unit);
    RUN_TEST(test_no_number);
    RUN_TEST(test_garbage);
    RUN_TEST(test_echoed_command_is_rejected);
    return UNITY_END();
}