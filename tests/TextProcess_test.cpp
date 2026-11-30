#include <type_traits>
#include <gtest/gtest.h>
#include "TextProcess.h"
#include <stdexcept>
#include <sstream>

using RainMachine::TextProcess;

static_assert(std::is_default_constructible_v<TextProcess>);
static_assert(!std::is_copy_constructible_v<TextProcess>);
static_assert(!std::is_move_constructible_v<TextProcess>);
static_assert(!std::is_copy_assignable_v<TextProcess>);
static_assert(!std::is_move_assignable_v<TextProcess>);


class TextProcessTest : public ::testing::Test
{
protected:
    TextProcess process{false}; //verbose off
};

TEST_F(TextProcessTest, Calibration_example)
{
    std::stringstream input;
    input<<"nine1two"<<std::endl;
    input<<"eightwofour"<<std::endl;
    input<<"abcone2threexyz"<<std::endl;
    input<<"xtwone3four"<<std::endl;
    input<<"4nineeightseven2"<<std::endl;
    input<<"zoneight234"<<std::endl;
    input<<"7pqrstsixteen"<<std::endl;

    std::uint64_t result = process.calibration(input);

    EXPECT_EQ(result,345);
}

TEST_F(TextProcessTest, Map_example)
{
    std::stringstream input;
    input<<"*4157..%1114.."<<std::endl;
    input<<"...*.........."<<std::endl;
    input<<"..35../66633.."<<std::endl;
    input<<"......#......."<<std::endl;
    input<<".4517+..1617*."<<std::endl;
    input<<".....+.58....."<<std::endl;
    input<<"..592........."<<std::endl;
    input<<"......%755...."<<std::endl;
    input<<"...$.*........"<<std::endl;
    input<<".%1664.598...."<<std::endl;
    input<<".%0500.%5559.."<<std::endl; //out of range
    input<<".%5954.%1228.."<<std::endl; //59°54′ 12°28′	1999,85 km	just in range
    input<<".%5955.%1228.."<<std::endl; //59°55′ 12°28′	2001,70 km	out of range


    testing::internal::CaptureStdout();

    process.map_locate(input);

    const auto output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(output,
              "41°57' 11°14' <In range>\n"
              "45°17' 16°17' <In range>\n"
              "5°0' 55°59'\n"
              "59°54' 12°28' <In range>\n"
              "59°55' 12°28'\n"
              );

}
