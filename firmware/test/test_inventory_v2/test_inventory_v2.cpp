#include <unity.h>
#include "domain/Spice.hpp"
#include "core/InventoryManager.hpp"
#include "services/InventoryCodec.hpp"

void setUp() {}
void tearDown() {}

void test_spice_uid() {
    Spice spice(5, "Papryka", "04B2C708");
    Spice oldSpice(6, "Pieprz");

    TEST_ASSERT_EQUAL_STRING("04B2C708", spice.getUid().c_str());
    TEST_ASSERT_TRUE(oldSpice.getUid().empty());
}

void test_find_uid() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(5, "Papryka", "04B2C708"));
    TEST_ASSERT_EQUAL_INT(5, inv.findSlotByUid("04B2C708"));
    TEST_ASSERT_EQUAL_INT(-1, inv.findSlotByUid("12345678"));
    TEST_ASSERT_EQUAL_INT(-1, inv.findSlotByUid(""));
}

void test_duplicate_uid() {
    InventoryManager inv;

    inv.addSpice(5, "Papryka", "04B2C708");
    TEST_ASSERT_FALSE(inv.addSpice(6, "Pieprz", "04B2C708"));
    TEST_ASSERT_EQUAL_INT(1, inv.getCount());
}

void test_invalid_uid() {
    InventoryManager inv;

    TEST_ASSERT_FALSE(inv.addSpice(1, "Sol", "ABC"));
    TEST_ASSERT_FALSE(inv.addSpice(1, "Sol", "GGGGGGGG"));
    TEST_ASSERT_FALSE(inv.addSpice(1, "Sol", "abcdef12"));
    TEST_ASSERT_TRUE(inv.addSpice(1, "Sol", "04A102FF003B19"));
    TEST_ASSERT_TRUE(inv.addSpice(2, "Pieprz", "0102030405060708090A"));
}

void test_assign_uid() {
    InventoryManager inv;

    inv.addSpice(1, "Papryka");
    inv.addSpice(2, "Pieprz", "12345678");

    TEST_ASSERT_FALSE(inv.assignUid(1, "12345678"));
    TEST_ASSERT_TRUE(inv.assignUid(1, "04B2C708"));
    TEST_ASSERT_FALSE(inv.assignUid(1, "ABCDEF12"));
    TEST_ASSERT_FALSE(inv.assignUid(3, "ABCDEF12"));
}

void test_rename_and_remove_uid() {
    InventoryManager inv;

    inv.addSpice(5, "Papryka", "04B2C708");

    TEST_ASSERT_TRUE(inv.renameSpice(5, "Chili"));
    TEST_ASSERT_EQUAL_STRING("04B2C708", inv.getSpiceUid(5).c_str());
    TEST_ASSERT_TRUE(inv.removeSpice(5));
    TEST_ASSERT_EQUAL_INT(-1, inv.findSlotByUid("04B2C708"));
    TEST_ASSERT_TRUE(inv.addSpice(6, "Pieprz", "04B2C708"));
}

void test_codec_roundtrip() {
    InventoryManager original;
    InventoryManager restored;

    original.addSpice(1, "Papryka", "04B2C708");
    original.addSpice(5, "Pieprz");
    original.addSpice(16, "Sol", "12345678");

    std::string data = InventoryCodec::encode(original);

    TEST_ASSERT_TRUE(InventoryCodec::decode(data, restored));
    TEST_ASSERT_EQUAL_INT(3, restored.getCount());
    TEST_ASSERT_EQUAL_STRING("Papryka", restored.getSpiceName(1).c_str());
    TEST_ASSERT_EQUAL_STRING("04B2C708", restored.getSpiceUid(1).c_str());
    TEST_ASSERT_TRUE(restored.getSpiceUid(5).empty());
    TEST_ASSERT_EQUAL_STRING("12345678", restored.getSpiceUid(16).c_str());
    TEST_ASSERT_FALSE(restored.isSlotOccupied(2));
}

void test_old_format() {
    InventoryManager inv;

    std::string data = "SC1\nPapryka\n" + std::string(15, '\n');

    TEST_ASSERT_TRUE(InventoryCodec::decode(data, inv));
    TEST_ASSERT_EQUAL_STRING("Papryka", inv.getSpiceName(1).c_str());
    TEST_ASSERT_TRUE(inv.getSpiceUid(1).empty());
}

void test_invalid_data() {
    InventoryManager inv;

    inv.addSpice(5, "Papryka", "04B2C708");

    TEST_ASSERT_FALSE(InventoryCodec::decode("SC2\nBROKEN", inv));

    std::string duplicate = "SC2\n04B2C708|Sol\n04B2C708|Pieprz\n" + std::string(14, '\n');

    TEST_ASSERT_FALSE(InventoryCodec::decode(duplicate, inv));
    TEST_ASSERT_EQUAL_INT(1, inv.getCount());
    TEST_ASSERT_EQUAL_STRING("Papryka", inv.getSpiceName(5).c_str());
}

int main() {
    UNITY_BEGIN();

    RUN_TEST(test_spice_uid);
    RUN_TEST(test_find_uid);
    RUN_TEST(test_duplicate_uid);
    RUN_TEST(test_invalid_uid);
    RUN_TEST(test_assign_uid);
    RUN_TEST(test_rename_and_remove_uid);
    RUN_TEST(test_codec_roundtrip);
    RUN_TEST(test_old_format);
    RUN_TEST(test_invalid_data);

    return UNITY_END();
}