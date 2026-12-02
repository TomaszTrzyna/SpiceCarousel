
#include <unity.h>

#include "domain/RfidUid.hpp"

void setUp() {
}

void tearDown() {
}

// Test 1 - UID 4 bajty
void test_uid_4_bytes() {

    const std::uint8_t bytes[] = {
        0x04, 0xB2, 0xC7, 0x08
    };

    TEST_ASSERT_EQUAL_STRING(
        "04B2C708",
        RfidUid::format(bytes, 4).c_str()
    );
}

// Test 2 - UID 7 bajtow
void test_uid_7_bytes() {

    const std::uint8_t bytes[] = {
        0x04, 0xA1, 0x02, 0xFF,
        0x00, 0x3B, 0x19
    };

    TEST_ASSERT_EQUAL_STRING(
        "04A102FF003B19",
        RfidUid::format(bytes, 7).c_str()
    );
}

// Test 3 - zera na poczatku
void test_uid_leading_zeros() {

    const std::uint8_t bytes[] = {
        0x00, 0x01, 0x02, 0x03
    };

    TEST_ASSERT_EQUAL_STRING(
        "00010203",
        RfidUid::format(bytes, 4).c_str()
    );
}

// Test 4 - nieprawidlowa dlugosc
void test_uid_invalid_length() {

    const std::uint8_t bytes[] = {
        0x01, 0x02, 0x03
    };

    TEST_ASSERT_TRUE(
        RfidUid::format(bytes, 3).empty()
    );

    TEST_ASSERT_TRUE(
        RfidUid::format(bytes, 0).empty()
    );
}

// Test 5 - pusty wskaznik
void test_uid_null_pointer() {

    TEST_ASSERT_TRUE(
        RfidUid::format(nullptr, 4).empty()
    );
}

// Test 6 - UID 10 bajtow
void test_uid_10_bytes() {

    const std::uint8_t bytes[] = {
        0x01, 0x02, 0x03, 0x04, 0x05,
        0x06, 0x07, 0x08, 0x09, 0x0A
    };

    TEST_ASSERT_EQUAL_STRING(
        "0102030405060708090A",
        RfidUid::format(bytes, 10).c_str()
    );
}

int main() {

    UNITY_BEGIN();

    RUN_TEST(test_uid_4_bytes);
    RUN_TEST(test_uid_7_bytes);
    RUN_TEST(test_uid_leading_zeros);
    RUN_TEST(test_uid_invalid_length);
    RUN_TEST(test_uid_null_pointer);
    RUN_TEST(test_uid_10_bytes);

    return UNITY_END();
}
