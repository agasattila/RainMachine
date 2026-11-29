#include "TextProcess.h"
#include "CalibrationParser.h"
#include <ranges>
#include <algorithm>

namespace RainMachine {

TextProcess::TextProcess(const bool bVerbose) : m_bVerbose(bVerbose)
{
}

std::uint64_t TextProcess::calibration(std::istream &is, const bool bAllowOverlap, const bool bAcceptZero)
{
    CalibrationParser parser(bAllowOverlap,bAcceptZero);
    const bool bVerbose = m_bVerbose;

    auto pipeline = std::views::istream<Line>(is)
                    | std::views::transform([&](const auto& line) {
                          auto result = parser.scan(line.str);

                          if (bVerbose) {
                              std::cout << line.str << " ";

                              if (result)
                                  std::cout << *result << '\n';
                              else
                                  std::cout << "syntax error\n";
                          }

                          return result;
                      });

    std::uint64_t sum = 0;

    std::ranges::for_each(pipeline, [&sum](const auto& result) {
        if (result)
            sum += *result;
    });

    std::cout << "Sum of calibration values: " << sum << '\n';

    return sum;
}


} // namespace RainMachine
