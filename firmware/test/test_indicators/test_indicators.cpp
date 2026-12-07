
#include <unity.h>

#include "domain/LedColor.hpp"
#include "core/PickupDetector.hpp"

void setUp() {
}

void tearDown() {
}

// ===== METODY POMOCNICZE =====

void assertChannels(
    LedColor color,
    bool red,
    bool green,
    bool blue
) {
    RgbChannels channels =
        getRgbChannels(color);

    TEST_ASSERT_EQUAL_INT(red, channels.red);
    TEST_ASSERT_EQUAL_INT(green, channels.green);
    TEST_ASSERT_EQUAL_INT(blue, channels.blue);
}

// ===== TESTY LED RGB =====

void test_primary_colors() {

    assertChannels(
        LedColor::Red, true, false, false);

    assertChannels(
        LedColor::Green, false, true, false);

    assertChannels(
        LedColor::Blue, false, false, true);
}

void test_secondary_colors() {

    assertChannels(
        LedColor::Yellow, true, true, false);

    assertChannels(
        LedColor::Cyan, false, true, true);

    assertChannels(
        LedColor::Magenta, true, false, true);
}

void test_white_and_off() {

    assertChannels(
        LedColor::White, true, true, true);

    assertChannels(
        LedColor::Off, false, false, false);
}

// ===== TESTY CZUJNIKA =====

void test_startup_present() {

    PickupDetector detector;

    TEST_ASSERT_TRUE(
        detector.getState() == PickupState::Unknown
    );

    TEST_ASSERT_TRUE(
        detector.update(true, 0)
            == PickupEvent::None
    );

    TEST_ASSERT_TRUE(
        detector.update(true, 50)
            == PickupEvent::None
    );

    TEST_ASSERT_TRUE(
        detector.getState() == PickupState::Present
    );
}

void test_startup_absent() {

    PickupDetector detector;

    detector.update(false, 0);

    TEST_ASSERT_TRUE(
        detector.update(false, 50)
            == PickupEvent::None
    );

    TEST_ASSERT_TRUE(
        detector.getState() == PickupState::Absent
    );
}

void test_removed_once() {

    PickupDetector detector;

    detector.update(true, 0);
    detector.update(true, 50);

    TEST_ASSERT_TRUE(
        detector.update(false, 100)
            == PickupEvent::None
    );

    TEST_ASSERT_TRUE(
        detector.update(false, 149)
            == PickupEvent::None
    );

    TEST_ASSERT_TRUE(
        detector.getState() == PickupState::Present
    );

    TEST_ASSERT_TRUE(
        detector.update(false, 150)
            == PickupEvent::Removed
    );

    TEST_ASSERT_TRUE(
        detector.getState() == PickupState::Absent
    );

    TEST_ASSERT_TRUE(
        detector.update(false, 200)
            == PickupEvent::None
    );
}

void test_returned_once() {

    PickupDetector detector;

    detector.update(false, 0);
    detector.update(false, 50);

    detector.update(true, 100);

    TEST_ASSERT_TRUE(
        detector.update(true, 150)
            == PickupEvent::Returned
    );

    TEST_ASSERT_TRUE(
        detector.getState() == PickupState::Present
    );

    TEST_ASSERT_TRUE(
        detector.update(true, 200)
            == PickupEvent::None
    );
}

void test_contact_bounce() {

    PickupDetector detector;

    detector.update(true, 0);
    detector.update(true, 50);

    detector.update(false, 100);
    detector.update(true, 110);
    detector.update(false, 120);

    TEST_ASSERT_TRUE(
        detector.update(false, 150)
            == PickupEvent::None
    );

    TEST_ASSERT_TRUE(
        detector.update(false, 169)
            == PickupEvent::None
    );

    TEST_ASSERT_TRUE(
        detector.update(false, 170)
            == PickupEvent::Removed
    );
}

void test_timer_overflow() {

    PickupDetector detector;

    detector.update(true, 0xFFFFFF00u);
    detector.update(true, 0xFFFFFF50u);

    detector.update(false, 0xFFFFFFF0u);

    TEST_ASSERT_TRUE(
        detector.update(false, 33u)
            == PickupEvent::None
    );

    TEST_ASSERT_TRUE(
        detector.update(false, 34u)
            == PickupEvent::Removed
    );
}

void test_detector_reset() {

    PickupDetector detector;

    detector.update(true, 0);
    detector.update(true, 50);

    detector.reset();

    TEST_ASSERT_TRUE(
        detector.getState() == PickupState::Unknown
    );

    detector.update(false, 100);

    TEST_ASSERT_TRUE(
        detector.update(false, 150)
            == PickupEvent::None
    );

    TEST_ASSERT_TRUE(
        detector.getState() == PickupState::Absent
    );
}


void test_short_false_trigger() {

    PickupDetector detector;

    // 0 ms - pojemnik obecny
    TEST_ASSERT_TRUE(
        detector.update(true, 0)
            == PickupEvent::None
    );

    // 50 ms - potwierdzenie obecnosci
    TEST_ASSERT_TRUE(
        detector.update(true, 50)
            == PickupEvent::None
    );

    // 100 ms - chwilowe zwolnienie krancowki
    TEST_ASSERT_TRUE(
        detector.update(false, 100)
            == PickupEvent::None
    );

    // 120 ms - krancowka ponownie wcisnieta
    TEST_ASSERT_TRUE(
        detector.update(true, 120)
            == PickupEvent::None
    );

    // 170 ms - sygnal stabilny
    TEST_ASSERT_TRUE(
        detector.update(true, 170)
            == PickupEvent::None
    );

    // 500 ms - nadal obecny pojemnik
    TEST_ASSERT_TRUE(
        detector.update(true, 500)
            == PickupEvent::None
    );

    // Koncowy stan musi byc Present
    TEST_ASSERT_TRUE(
        detector.getState()
            == PickupState::Present
    );
}

// ===== URUCHAMIANIE TESTOW =====

int main() {

    UNITY_BEGIN();

    RUN_TEST(test_primary_colors);
    RUN_TEST(test_secondary_colors);
    RUN_TEST(test_white_and_off);

    RUN_TEST(test_startup_present);
    RUN_TEST(test_startup_absent);
    RUN_TEST(test_removed_once);
    RUN_TEST(test_returned_once);
    RUN_TEST(test_contact_bounce);
    RUN_TEST(test_timer_overflow);
    RUN_TEST(test_detector_reset);
    RUN_TEST(test_short_false_trigger);

    return UNITY_END();
}
