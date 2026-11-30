#include <type_traits>
#include <gtest/gtest.h>
#include "MapParser.h"
#include <stdexcept>

using RainMachine::MapParser;

static_assert(std::is_default_constructible_v<MapParser>);
static_assert(!std::is_copy_constructible_v<MapParser>);
static_assert(!std::is_move_constructible_v<MapParser>);
static_assert(!std::is_copy_assignable_v<MapParser>);
static_assert(!std::is_move_assignable_v<MapParser>);



class MapParserTest : public ::testing::Test
{
protected:
    MapParser parser; //overlap enabled (non-overlap already tested for lexer)
};

TEST_F(MapParserTest, EdgeCases)
{
    MapParser::Result_t result;

    result = parser.scan("");
    ASSERT_EQ(result.has_value(), false);

    result = parser.scan("..*4516..");
    ASSERT_EQ(result.has_value(), false);

    result = parser.scan("..*4560..%1114.."); //invalid minute
    ASSERT_EQ(result.has_value(), false);

    result = parser.scan("*4157..%1114..*4251");
    ASSERT_EQ(result.has_value(), false);
}

TEST_F(MapParserTest, ValidCases)
{
    MapParser::Result_t result;

    result = parser.scan("*4157..%1114..");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result->latitude,MapParser::Angle(41,57));
    EXPECT_EQ(result->longitude,MapParser::Angle(11,14));

    result = parser.scan(".4517+..1617*.");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result->latitude,MapParser::Angle(45,17));
    EXPECT_EQ(result->longitude,MapParser::Angle(16,17));

    result = parser.scan(".4157%1114..");
    ASSERT_EQ(result.has_value(), true);
    EXPECT_EQ(result->latitude,MapParser::Angle(41,57));
    EXPECT_EQ(result->longitude,MapParser::Angle(11,14));

}
