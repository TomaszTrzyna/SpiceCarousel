#include <unity.h>
#include "domain/Command.hpp"
#include "core/CommandRegistry.hpp"
#include "core/CommandRouter.hpp"
#include "domain/CommandResult.hpp"

CommandRouter router;

void setUp() {}
void tearDown() {}

// ===== REJESTR POLECEN =====

void test_registry() {

    const CommandDefinition* definition = CommandRegistry::find("add");

    TEST_ASSERT_NOT_NULL(definition);

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Add), static_cast<int>(definition->type));

    TEST_ASSERT_EQUAL_INT(static_cast<int>(ArgumentType::SlotAndName), static_cast<int>(definition->arguments));

    TEST_ASSERT_NULL(CommandRegistry::find("unknown"));
}

// ===== POPRAWNE POLECENIA =====

void test_select_command() {

    Command cmd = router.parse("select Papryka");

    TEST_ASSERT_TRUE(cmd.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Select), static_cast<int>(cmd.type));

    TEST_ASSERT_EQUAL_STRING("Papryka", cmd.name.c_str());
}

void test_case_and_whitespace() {

    Command cmd = router.parse("   SELECT   Pieprz czarny  ");

    TEST_ASSERT_TRUE(cmd.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Select),static_cast<int>(cmd.type));

    TEST_ASSERT_EQUAL_STRING("Pieprz czarny", cmd.name.c_str());
}

void test_add_command() {

    Command cmd = router.parse("add 5 Pieprz czarny");

    TEST_ASSERT_TRUE(cmd.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Add), static_cast<int>(cmd.type));

    TEST_ASSERT_EQUAL_INT(5, cmd.slot);

    TEST_ASSERT_EQUAL_STRING("Pieprz czarny", cmd.name.c_str());
}

void test_rename_command() {

    Command cmd = router.parse("rename 16 Kurkuma mielona");

    TEST_ASSERT_TRUE(cmd.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Rename), static_cast<int>(cmd.type));

    TEST_ASSERT_EQUAL_INT(16, cmd.slot);

    TEST_ASSERT_EQUAL_STRING("Kurkuma mielona", cmd.name.c_str());
}

void test_remove_command() {

    Command cmd = router.parse("remove 7");

    TEST_ASSERT_TRUE(cmd.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Remove), static_cast<int>(cmd.type));

    TEST_ASSERT_EQUAL_INT(7, cmd.slot);
}

void test_commands_without_arguments() {

    Command list = router.parse("list");
    Command home = router.parse("home");
    Command status = router.parse("status");
    Command help = router.parse("help");

    TEST_ASSERT_TRUE(list.isValid());
    TEST_ASSERT_TRUE(home.isValid());
    TEST_ASSERT_TRUE(status.isValid());
    TEST_ASSERT_TRUE(help.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::List), static_cast<int>(list.type));

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Home), static_cast<int>(home.type));

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Status), static_cast<int>(status.type));

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Help), static_cast<int>(help.type));
}

// ===== BLEDNE POLECENIA =====

void test_missing_arguments() {

    const char* inputs[] = {
        "select",
        "add",
        "add 5",
        "remove",
        "rename 10"
    };

    for (const char* input : inputs) {

        Command cmd = router.parse(input);

        TEST_ASSERT_FALSE(cmd.isValid());

        TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::MissingArgument),static_cast<int>(cmd.error));
    }
}

void test_unexpected_arguments() {

    const char* inputs[] = {
        "list 5",
        "home Papryka",
        "status 1",
        "help add",
        "remove 5 Papryka"
    };

    for (const char* input : inputs) {

        Command cmd = router.parse(input);

        TEST_ASSERT_FALSE(cmd.isValid());

        TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::UnexpectedArgument), static_cast<int>(cmd.error));
    }
}

void test_invalid_slots() {

    const char* inputs[] = {
        "remove 0",
        "remove 17",
        "remove -1",
        "add abc Papryka",
        "add 5abc Papryka",
        "rename 999999999999999999999 Sol"
    };

    for (const char* input : inputs) {
        Command cmd = router.parse(input);

        TEST_ASSERT_FALSE(cmd.isValid());

        TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::InvalidSlot), static_cast<int>(cmd.error));
    }
}

void test_boundary_slots() {

    Command first = router.parse("add 1 Sol");
    Command last = router.parse("add 16 Pieprz");
    Command leadingZero = router.parse("remove 05");

    TEST_ASSERT_TRUE(first.isValid());
    TEST_ASSERT_TRUE(last.isValid());
    TEST_ASSERT_TRUE(leadingZero.isValid());

    TEST_ASSERT_EQUAL_INT(1, first.slot);
    TEST_ASSERT_EQUAL_INT(16, last.slot);
    TEST_ASSERT_EQUAL_INT(5, leadingZero.slot);
}

void test_invalid_name() {

    std::string longName(101, 'a');

    Command cmd = router.parse("select " + longName);

    TEST_ASSERT_FALSE(cmd.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::InvalidName), static_cast<int>(cmd.error));
}

void test_empty_command() {

    Command cmd = router.parse("");
    Command spaces = router.parse("   ");

    TEST_ASSERT_FALSE(cmd.isValid());
    TEST_ASSERT_FALSE(spaces.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::EmptyCommand), static_cast<int>(cmd.error));

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::EmptyCommand), static_cast<int>(spaces.error));
}

void test_unknown_command() {

    Command cmd = router.parse("xyz");

    TEST_ASSERT_FALSE(cmd.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::UnknownCommand), static_cast<int>(cmd.error));
}

void test_invalid_format() {

    Command newline = router.parse("select Papryka\nremove 5");

    Command carriageReturn = router.parse("select Papryka\r");

    std::string withNull("list\0help", 9);
    Command nullCharacter = router.parse(withNull);

    TEST_ASSERT_FALSE(newline.isValid());
    TEST_ASSERT_FALSE(carriageReturn.isValid());
    TEST_ASSERT_FALSE(nullCharacter.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::InvalidFormat), static_cast<int>(newline.error));

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::InvalidFormat), static_cast<int>(carriageReturn.error));

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::InvalidFormat), static_cast<int>(nullCharacter.error));
}

void test_pick_alias()
{
    Command cmd = router.parse("pick Papryka");

    TEST_ASSERT_TRUE(cmd.isValid());

    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandType::Select), static_cast<int>(cmd.type));

    TEST_ASSERT_EQUAL_STRING("Papryka", cmd.name.c_str());
}

void test_name_length_boundary()
{
    std::string name99(99, 'a');
    std::string name100(100, 'a');
    std::string name101(101, 'a');

    Command cmd99 = router.parse("select " + name99);
    TEST_ASSERT_TRUE(cmd99.isValid());
    Command cmd100 = router.parse("select " + name100);
    TEST_ASSERT_TRUE(cmd100.isValid());
    Command cmd101 = router.parse("select " + name101);
    TEST_ASSERT_FALSE(cmd101.isValid());
    TEST_ASSERT_EQUAL_INT(static_cast<int>(CommandError::InvalidName), static_cast<int>(cmd101.error));
}

void test_new_commands() {
    Command bind = router.parse("bind 5");
    Command goTo = router.parse("goto 16");

    TEST_ASSERT_TRUE(bind.isValid());
    TEST_ASSERT_TRUE(goTo.isValid());

    TEST_ASSERT_TRUE(bind.type == CommandType::Bind);
    TEST_ASSERT_TRUE(goTo.type == CommandType::GoTo);

    TEST_ASSERT_EQUAL_INT(5, bind.slot);
    TEST_ASSERT_EQUAL_INT(16, goTo.slot);

    TEST_ASSERT_FALSE(router.parse("bind 17").isValid());
    TEST_ASSERT_FALSE(router.parse("goto").isValid());
}

void test_command_result() {
    CommandResult success = {ExecutionCode::Success, "OK", 5};

    CommandResult failure = {ExecutionCode::RfidMismatch, "ERROR", 5};

    TEST_ASSERT_TRUE(success.ok());
    TEST_ASSERT_FALSE(failure.ok());
}

// ===== URUCHAMIANIE TESTOW =====

int main() {

    UNITY_BEGIN();

    RUN_TEST(test_registry);
    RUN_TEST(test_select_command);
    RUN_TEST(test_case_and_whitespace);
    RUN_TEST(test_add_command);
    RUN_TEST(test_rename_command);
    RUN_TEST(test_remove_command);
    RUN_TEST(test_commands_without_arguments);
    RUN_TEST(test_missing_arguments);
    RUN_TEST(test_unexpected_arguments);
    RUN_TEST(test_invalid_slots);
    RUN_TEST(test_boundary_slots);
    RUN_TEST(test_invalid_name);
    RUN_TEST(test_empty_command);
    RUN_TEST(test_unknown_command);
    RUN_TEST(test_invalid_format);
    RUN_TEST(test_pick_alias);
    RUN_TEST(test_name_length_boundary);
    RUN_TEST(test_new_commands);
    RUN_TEST(test_command_result);

    return UNITY_END();
}
