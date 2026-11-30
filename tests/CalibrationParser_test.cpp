#include <type_traits>
#include <gtest/gtest.h>
#include "CalibrationParser.h"
#include <stdexcept>


using RainMachine::CalibrationParser;

static_assert(std::is_default_constructible_v<CalibrationParser>);
static_assert(!std::is_copy_constructible_v<CalibrationParser>);
static_assert(!std::is_move_constructible_v<CalibrationParser>);
static_assert(!std::is_copy_assignable_v<CalibrationParser>);
static_assert(!std::is_move_assignable_v<CalibrationParser>);


class CalibrationParserTest : public ::testing::Test
{
protected:
    CalibrationParser calibration;
    CalibrationParser calibration_no_overlap{false};
};

TEST_F(CalibrationParserTest, Emptyline)
{
    CalibrationParser::Result_t result;

    result = calibration.scan("");

    ASSERT_EQ(result.has_value(), false);
}

TEST_F(CalibrationParserTest, Invalidline)
{
    CalibrationParser::Result_t result;

    result = calibration.scan("sdfsfdonesdf"); //valid with overlap
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result.value(),11);

    result = calibration_no_overlap.scan("sdfsfdonesdf");
    ASSERT_EQ(result.has_value(), false);

    result = calibration.scan("sdfsf");
    ASSERT_EQ(result.has_value(), false);
}

TEST_F(CalibrationParserTest, valid_patterns)
{
    CalibrationParser::Result_t result;

    result = calibration.scan("nine1two");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result.value(),92);

    result = calibration.scan("eightwofour");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result.value(),84);

    result = calibration.scan("abcone2threexyz");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result.value(),13);

    result = calibration.scan("xtwone3four");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result.value(),24);

    result = calibration.scan("4nineeightseven2");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result.value(),42);

    result = calibration.scan("zoneight234");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result.value(),14);

    result = calibration.scan("7pqrstsixteen");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result.value(),76);

}
