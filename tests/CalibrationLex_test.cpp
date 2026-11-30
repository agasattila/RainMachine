#include <type_traits>
#include <gtest/gtest.h>
#include "CalibrationLex.h"
#include <stdexcept>


using RainMachine::CalibrationLex;

static_assert(std::is_default_constructible_v<CalibrationLex>);
static_assert(!std::is_copy_constructible_v<CalibrationLex>);
static_assert(!std::is_move_constructible_v<CalibrationLex>);
static_assert(!std::is_copy_assignable_v<CalibrationLex>);
static_assert(!std::is_move_assignable_v<CalibrationLex>);


class CalibrationLexTest : public ::testing::Test
{
protected:
    CalibrationLex lex;
    CalibrationLex lexAcceptsZero{true};
};

//------- InvalidPrefix
TEST_F(CalibrationLexTest, InvalidPrefix)
{
    CalibrationLex::Token_t token;

    token = lex.scan("dfgdfgfdgfd");

    ASSERT_EQ(token.has_value(), false);
}

TEST_F(CalibrationLexTest, InvalidPrefix_Reverse)
{
    CalibrationLex::Token_t token;

    token = lex.scan("dfgdfgfdgfd",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), false);
}

//--------- EmptyPrefix
TEST_F(CalibrationLexTest, EmptyPrefix)
{
    CalibrationLex::Token_t token;

    token = lex.scan("");

    ASSERT_EQ(token.has_value(), false);
}

TEST_F(CalibrationLexTest, EmptyPrefix_Reverse)
{
    CalibrationLex::Token_t token;

    token = lex.scan("",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), false);
}

//-------- ValidPrefix
TEST_F(CalibrationLexTest, ValidPrefix)
{
    CalibrationLex::Token_t token;

    token = lex.scan("threefive");

    ASSERT_EQ(token.has_value(), true);


    token = lex.scan("threefive");

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 3u);
    EXPECT_EQ(token.value().pos, 0u);
    EXPECT_EQ(token.value().length, 5u);

    token = lex.scan("fgfgthreefive");

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 3u);
    EXPECT_EQ(token.value().pos, 4u);
    EXPECT_EQ(token.value().length, 5u);

    token = lex.scan("3five");

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 3u);
    EXPECT_EQ(token.value().pos, 0u);
    EXPECT_EQ(token.value().length, 1u);

    token = lex.scan("fgfg3five");

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 3u);
    EXPECT_EQ(token.value().pos, 4u);
    EXPECT_EQ(token.value().length, 1u);
}

TEST_F(CalibrationLexTest, ValidPrefix_Reverse)
{
    CalibrationLex::Token_t token;

    token = lex.scan("threefive",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), true);


    token = lex.scan("threefive",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 5u);
    EXPECT_EQ(token.value().pos, 5u);
    EXPECT_EQ(token.value().length, 4u);

    token = lex.scan("threefivehfgh",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 5u);
    EXPECT_EQ(token.value().pos, 5u);
    EXPECT_EQ(token.value().length, 4u);

    token = lex.scan("3five6",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 6u);
    EXPECT_EQ(token.value().pos, 5u);
    EXPECT_EQ(token.value().length, 1u);

    token = lex.scan("fgfg23ive",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 3u);
    EXPECT_EQ(token.value().pos, 5u);
    EXPECT_EQ(token.value().length, 1u);
}

//-------- Zero_Nonzero
TEST_F(CalibrationLexTest, Zero_Nonzero)
{
    CalibrationLex::Token_t token;

    token = lex.scan("0five");

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 5u);
    EXPECT_EQ(token.value().pos, 1u);
    EXPECT_EQ(token.value().length, 4u);


    token = lexAcceptsZero.scan("0five");

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 0u);
    EXPECT_EQ(token.value().pos, 0u);
    EXPECT_EQ(token.value().length, 1u);

    token = lexAcceptsZero.scan("dfdzerofive");

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 0u);
    EXPECT_EQ(token.value().pos, 3u);
    EXPECT_EQ(token.value().length, 4u);
}

TEST_F(CalibrationLexTest, Zero_Nonzero_Reverse)
{
    CalibrationLex::Token_t token;

    token = lex.scan("five0",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 5u);
    EXPECT_EQ(token.value().pos, 0u);
    EXPECT_EQ(token.value().length, 4u);


    token = lexAcceptsZero.scan("five0",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 0u);
    EXPECT_EQ(token.value().pos, 4u);
    EXPECT_EQ(token.value().length, 1u);

    token = lexAcceptsZero.scan("dfdzerove",CalibrationLex::eReverse);

    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 0u);
    EXPECT_EQ(token.value().pos, 3u);
    EXPECT_EQ(token.value().length, 4u);
}

//------- First_Last
TEST_F(CalibrationLexTest, First_Last)
{
    CalibrationLex::Token_t token;

    //Normal Lex
    token = lex.scan("1five");
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 1u);

    token = lex.scan("onefive");
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 1u);

    token = lex.scan("9five");
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 9u);

    token = lex.scan("ninefive");
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 9u);

    //With zero lex
    token = lexAcceptsZero.scan("0five");
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 0u);

    token = lexAcceptsZero.scan("zerofive");
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 0u);

    token = lexAcceptsZero.scan("9five");
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 9u);

    token = lexAcceptsZero.scan("ninefive");
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 9u);
}

TEST_F(CalibrationLexTest, First_Last_Reverse)
{
    CalibrationLex::Token_t token;

    //Normal Lex
    token = lex.scan("five1",CalibrationLex::eReverse);
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 1u);

    token = lex.scan("fiveone",CalibrationLex::eReverse);
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 1u);

    token = lex.scan("five9",CalibrationLex::eReverse);
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 9u);

    token = lex.scan("fivenine",CalibrationLex::eReverse);
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 9u);

    //With zero lex
    token = lexAcceptsZero.scan("five0",CalibrationLex::eReverse);
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 0u);

    token = lexAcceptsZero.scan("fivezero",CalibrationLex::eReverse);
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 0u);

    token = lexAcceptsZero.scan("five9",CalibrationLex::eReverse);
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 9u);

    token = lexAcceptsZero.scan("fivenine",CalibrationLex::eReverse);
    ASSERT_EQ(token.has_value(), true);
    EXPECT_EQ(token.value().value, 9u);
}
