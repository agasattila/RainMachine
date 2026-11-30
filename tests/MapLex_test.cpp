#include <type_traits>
#include <gtest/gtest.h>
#include "MapLex.h"
#include <stdexcept>

using RainMachine::MapLex;

static_assert(std::is_default_constructible_v<MapLex>);
static_assert(!std::is_copy_constructible_v<MapLex>);
static_assert(!std::is_move_constructible_v<MapLex>);
static_assert(!std::is_copy_assignable_v<MapLex>);
static_assert(!std::is_move_assignable_v<MapLex>);

static_assert(std::is_default_constructible_v<MapLex::Angle>);
static_assert(std::is_copy_constructible_v<MapLex::Angle>);
static_assert(std::is_move_constructible_v<MapLex::Angle>);
static_assert(std::is_copy_assignable_v<MapLex::Angle>);
static_assert(std::is_move_assignable_v<MapLex::Angle>);


class MapLexTest : public ::testing::Test
{
protected:
    MapLex maplex; //overlap enabled
    MapLex maplex_strict{false}; //overlap disabled
    MapLex maplex_overflow{true,true}; //overlap and overflow enabled
};

TEST(AngleTest, Angle_class)
{
    {
        MapLex::Angle angle;
        EXPECT_EQ(angle.toMinute(),0);
    }

    {
        MapLex::Angle angle(1,30);
        EXPECT_EQ(angle.toMinute(),90);
    }

    EXPECT_THROW((MapLex::Angle{1,60}),std::range_error);
    EXPECT_THROW((MapLex::Angle{-1,30}),std::range_error);
    EXPECT_THROW((MapLex::Angle{1,-1}),std::range_error);

    {
        MapLex::Angle angle1(1,30);
        MapLex::Angle angle2(1,30);
        MapLex::Angle angle3(1,31);
        MapLex::Angle angle4(2,30);

        EXPECT_EQ(angle1,angle2);
        EXPECT_LT(angle1,angle3);
        EXPECT_LT(angle3,angle4);
        EXPECT_GT(angle3,angle2);
        EXPECT_GT(angle4,angle3);

        EXPECT_LE(angle1,angle2);
        EXPECT_GE(angle1,angle2);
    }

}

TEST_F(MapLexTest, Emptyline)
{
    MapLex::AngleVector result;

    result = maplex.scan("");
    ASSERT_EQ(result.size(), 0);

    result = maplex_strict.scan("");
    ASSERT_EQ(result.size(), 0);
}

TEST_F(MapLexTest, InvalidCoordinates)
{
    MapLex::AngleVector result;

    //Overlap enabled
    result = maplex.scan("4512");
    ASSERT_EQ(result.size(), 0);

    result = maplex.scan("...4512...");
    ASSERT_EQ(result.size(), 0);

    result = maplex.scan("..456");
    ASSERT_EQ(result.size(), 0);

    result = maplex.scan("..456..");
    ASSERT_EQ(result.size(), 0);

    result = maplex.scan("..*456..");
    ASSERT_EQ(result.size(), 0);

    result = maplex.scan("..456*..");
    ASSERT_EQ(result.size(), 0);

    result = maplex.scan("..*12345..");
    ASSERT_EQ(result.size(), 0);

    result = maplex.scan("..12345*..");
    ASSERT_EQ(result.size(), 0);

    result = maplex.scan("..4567*.."); // minute out of range
    ASSERT_EQ(result.size(), 0);

    //Strict
    result = maplex_strict.scan("4512");
    ASSERT_EQ(result.size(), 0);

    result = maplex_strict.scan("...4512...");
    ASSERT_EQ(result.size(), 0);

    result = maplex_strict.scan("..456");
    ASSERT_EQ(result.size(), 0);

    result = maplex_strict.scan("..456..");
    ASSERT_EQ(result.size(), 0);

    result = maplex_strict.scan("..*456..");
    ASSERT_EQ(result.size(), 0);

    result = maplex_strict.scan("..456*..");
    ASSERT_EQ(result.size(), 0);

    result = maplex_strict.scan("..*12345..");
    ASSERT_EQ(result.size(), 0);

    result = maplex_strict.scan("..12345*..");
    ASSERT_EQ(result.size(), 0);

    result = maplex_strict.scan("..4567*.."); // minute out of range
    ASSERT_EQ(result.size(), 0);
}

TEST_F(MapLexTest, ValidCoordinates)
{
    MapLex::AngleVector result;

    //Overlap enabled
    result = maplex.scan("*4157..%1114..");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));

    result = maplex.scan("..*4157..%1114..");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));

    result = maplex.scan("..*4157..%1114");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));

    result = maplex.scan("..4157*..1114%");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));


    result = maplex.scan("..4157*1114");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));


    //Strict
    result = maplex_strict.scan("*4157..%1114..");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));

    result = maplex_strict.scan("..*4157..%1114..");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));

    result = maplex_strict.scan("..*4157..%1114");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));

    result = maplex_strict.scan("..4157*..1114%");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));


    result = maplex_strict.scan("..4157*1114");
    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));

    result = maplex_strict.scan("..4157*1114%");
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0],MapLex::Angle(41,57));
    EXPECT_EQ(result[1],MapLex::Angle(11,14));
}

TEST_F(MapLexTest, Coordinate_Overflow)
{
    MapLex::AngleVector result;

    result = maplex_overflow.scan("..4566=...");
    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0],MapLex::Angle(46,6));
}

