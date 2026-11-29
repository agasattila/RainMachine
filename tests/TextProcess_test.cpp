#include <type_traits>
#include <gtest/gtest.h>
#include "TextProcess.h"
#include <stdexcept>
#include <sstream>

using RainMachine::TextProcess;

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
