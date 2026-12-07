
#include <unity.h>
#include <string>

#include "domain/Spice.hpp"
#include "core/InventoryManager.hpp"

void setUp() {
}

void tearDown() {
}

// ===== SPICE =====

void test_spice_constructor() {
    Spice spice(5, "Papryka");

    TEST_ASSERT_EQUAL_INT(5, spice.getSlot());
    TEST_ASSERT_EQUAL_STRING(
        "Papryka", spice.getName().c_str()
    );
}

void test_spice_rename() {
    Spice spice(5, "Papryka");
    spice.setName("Pieprz");

    TEST_ASSERT_EQUAL_STRING(
        "Pieprz", spice.getName().c_str()
    );

    TEST_ASSERT_EQUAL_INT(5, spice.getSlot());
}

// ===== INVENTORY MANAGER =====

void test_empty_inventory() {
    InventoryManager inv;

    TEST_ASSERT_EQUAL_INT(0, inv.getCount());
    TEST_ASSERT_FALSE(inv.isSlotOccupied(1));
    TEST_ASSERT_EQUAL_INT(-1, inv.findSlotByName("Sol"));
    TEST_ASSERT_EQUAL_STRING(
        "", inv.getSpiceName(1).c_str()
    );
}

void test_add_spice() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(5, "Papryka"));
    TEST_ASSERT_TRUE(inv.isSlotOccupied(5));
    TEST_ASSERT_EQUAL_INT(1, inv.getCount());

    TEST_ASSERT_EQUAL_STRING(
        "Papryka", inv.getSpiceName(5).c_str()
    );
}

void test_invalid_slots() {
    InventoryManager inv;

    TEST_ASSERT_FALSE(inv.addSpice(-1, "Sol"));
    TEST_ASSERT_FALSE(inv.addSpice(0, "Sol"));
    TEST_ASSERT_FALSE(inv.addSpice(17, "Sol"));

    TEST_ASSERT_EQUAL_INT(0, inv.getCount());
}

void test_boundary_slots() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(1, "Sol"));
    TEST_ASSERT_TRUE(inv.addSpice(16, "Pieprz"));
    TEST_ASSERT_EQUAL_INT(2, inv.getCount());
}

void test_duplicate_slot() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(1, "Papryka"));
    TEST_ASSERT_FALSE(inv.addSpice(1, "Pieprz"));

    TEST_ASSERT_EQUAL_INT(1, inv.getCount());

    TEST_ASSERT_EQUAL_STRING(
        "Papryka", inv.getSpiceName(1).c_str()
    );
}

void test_duplicate_name() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(1, "Papryka"));
    TEST_ASSERT_FALSE(inv.addSpice(2, "PAPRYKA"));

    TEST_ASSERT_EQUAL_INT(1, inv.getCount());
}

void test_find_spice() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(5, "Papryka"));

    TEST_ASSERT_EQUAL_INT(
        5, inv.findSlotByName("pAPRYKA")
    );

    TEST_ASSERT_EQUAL_INT(
        -1, inv.findSlotByName("Kurkuma")
    );
}

void test_invalid_names() {
    InventoryManager inv;

    TEST_ASSERT_FALSE(inv.addSpice(1, ""));
    TEST_ASSERT_FALSE(inv.addSpice(1, "Sol\nTest"));
    TEST_ASSERT_FALSE(inv.addSpice(1, "Sol\rTest"));

    std::string longName(101, 'a');
    TEST_ASSERT_FALSE(inv.addSpice(1, longName));

    std::string withNull("a\0b", 3);
    TEST_ASSERT_FALSE(inv.addSpice(1, withNull));

    TEST_ASSERT_EQUAL_INT(0, inv.getCount());
}

void test_maximum_name_length() {
    InventoryManager inv;

    std::string name(100, 'a');

    TEST_ASSERT_TRUE(inv.addSpice(1, name));
}

void test_rename_spice() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(1, "Papryka"));
    TEST_ASSERT_TRUE(inv.renameSpice(1, "Kurkuma"));

    TEST_ASSERT_EQUAL_INT(
        1, inv.findSlotByName("Kurkuma")
    );

    TEST_ASSERT_EQUAL_INT(
        -1, inv.findSlotByName("Papryka")
    );

    TEST_ASSERT_TRUE(inv.renameSpice(1, "KURKUMA"));
}

void test_invalid_rename() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(1, "Papryka"));
    TEST_ASSERT_TRUE(inv.addSpice(2, "Pieprz"));

    TEST_ASSERT_FALSE(inv.renameSpice(1, "PIEPRZ"));
    TEST_ASSERT_FALSE(inv.renameSpice(1, ""));
    TEST_ASSERT_FALSE(inv.renameSpice(1, "a\nb"));
    TEST_ASSERT_FALSE(inv.renameSpice(5, "Sol"));

    TEST_ASSERT_EQUAL_STRING(
        "Papryka", inv.getSpiceName(1).c_str()
    );
}

void test_remove_spice() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(1, "Papryka"));
    TEST_ASSERT_TRUE(inv.removeSpice(1));

    TEST_ASSERT_FALSE(inv.isSlotOccupied(1));
    TEST_ASSERT_FALSE(inv.removeSpice(1));
    TEST_ASSERT_EQUAL_INT(0, inv.getCount());

    TEST_ASSERT_TRUE(inv.addSpice(1, "Kurkuma"));
}

void test_full_inventory() {
    InventoryManager inv;

    for (int i = 1; i <= 16; i++) {
        std::string name = "Test" + std::to_string(i);

        TEST_ASSERT_TRUE(inv.addSpice(i, name));
    }

    TEST_ASSERT_EQUAL_INT(16, inv.getCount());
    TEST_ASSERT_FALSE(inv.addSpice(16, "Extra"));
}

void test_clear_inventory() {
    InventoryManager inv;

    TEST_ASSERT_TRUE(inv.addSpice(1, "Papryka"));
    TEST_ASSERT_TRUE(inv.addSpice(16, "Pieprz"));

    inv.clearInventory();

    TEST_ASSERT_EQUAL_INT(0, inv.getCount());
    TEST_ASSERT_FALSE(inv.isSlotOccupied(1));
    TEST_ASSERT_FALSE(inv.isSlotOccupied(16));
}

// ===== URUCHAMIANIE TESTOW =====

int main() {
    UNITY_BEGIN();

    RUN_TEST(test_spice_constructor);
    RUN_TEST(test_spice_rename);
    RUN_TEST(test_empty_inventory);
    RUN_TEST(test_add_spice);
    RUN_TEST(test_invalid_slots);
    RUN_TEST(test_boundary_slots);
    RUN_TEST(test_duplicate_slot);
    RUN_TEST(test_duplicate_name);
    RUN_TEST(test_find_spice);
    RUN_TEST(test_invalid_names);
    RUN_TEST(test_maximum_name_length);
    RUN_TEST(test_rename_spice);
    RUN_TEST(test_invalid_rename);
    RUN_TEST(test_remove_spice);
    RUN_TEST(test_full_inventory);
    RUN_TEST(test_clear_inventory);

    return UNITY_END();
}
