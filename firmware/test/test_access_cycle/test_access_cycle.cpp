
#include <unity.h>

#include "core/AccessCycle.hpp"
#include "core/CommandRouter.hpp"

void setUp() {}
void tearDown() {}

void test_initial_state() {

    AccessCycle cycle;

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::Idle);

    TEST_ASSERT_TRUE(
        cycle.allows(CommandType::Select, 0));

    TEST_ASSERT_TRUE(
        cycle.allows(CommandType::Home, 0));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Add, 5));
}

void test_start_pickup() {

    AccessCycle cycle;

    cycle.startPickup(5);

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::WaitingRemoval);

    TEST_ASSERT_EQUAL_INT(5, cycle.getSlot());

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Select, 0));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Home, 0));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::GoTo, 6));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Remove, 5));

    TEST_ASSERT_TRUE(
        cycle.allows(CommandType::Status, 0));
}

void test_pickup_transition() {

    AccessCycle cycle;

    cycle.startPickup(5);

    cycle.observe(PickupState::Unknown);

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::WaitingRemoval);

    cycle.observe(PickupState::Present, true);

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::WaitingRemoval);

    cycle.observe(PickupState::Absent);

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::WaitingReturn);
}

void test_correct_return() {

    AccessCycle cycle;

    cycle.startPickup(5);

    cycle.observe(PickupState::Absent);
    cycle.observe(PickupState::Present, true);

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::Idle);

    TEST_ASSERT_EQUAL_INT(0, cycle.getSlot());

    TEST_ASSERT_TRUE(
        cycle.allows(CommandType::Select, 0));
}

void test_wrong_return() {

    AccessCycle cycle;

    cycle.startPickup(5);

    cycle.observe(PickupState::Absent);
    cycle.observe(PickupState::Present, false);

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::WaitingReturn);

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::GoTo, 6));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Done, 0));

    cycle.observe(PickupState::Absent, true);

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::WaitingReturn);
}

void test_service_mode() {

    AccessCycle cycle;

    cycle.startService(5);

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::Service);

    TEST_ASSERT_TRUE(
        cycle.allows(CommandType::Add, 5));

    TEST_ASSERT_TRUE(
        cycle.allows(CommandType::Remove, 5));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Add, 6));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Home, 0));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::GoTo, 6));

    TEST_ASSERT_TRUE(
        cycle.allows(CommandType::Done, 0));

    cycle.reset();

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::Idle);
}

void test_fault_mode() {

    AccessCycle cycle;

    cycle.fail();

    TEST_ASSERT_TRUE(
        cycle.getState() == AccessState::Fault);

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Select, 0));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Home, 0, false));

    TEST_ASSERT_TRUE(
        cycle.allows(CommandType::Home, 0, true));

    TEST_ASSERT_TRUE(
        cycle.allows(CommandType::Status, 0));

    TEST_ASSERT_FALSE(
        cycle.allows(CommandType::Done, 0));
}

void test_done_command() {

    CommandRouter router;

    Command command = router.parse("done");

    TEST_ASSERT_TRUE(command.isValid());

    TEST_ASSERT_TRUE(
        command.type == CommandType::Done);

    TEST_ASSERT_FALSE(
        router.parse("done 5").isValid());
}

int main() {

    UNITY_BEGIN();

    RUN_TEST(test_initial_state);
    RUN_TEST(test_start_pickup);
    RUN_TEST(test_pickup_transition);
    RUN_TEST(test_correct_return);
    RUN_TEST(test_wrong_return);
    RUN_TEST(test_service_mode);
    RUN_TEST(test_fault_mode);
    RUN_TEST(test_done_command);

    return UNITY_END();
}
