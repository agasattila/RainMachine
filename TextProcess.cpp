#include "TextProcess.h"
#include "CalibrationParser.h"
#include "MapParser.h"
#include <ranges>
#include <algorithm>
#include <cstdint>

namespace RainMachine {

TextProcess::TextProcess(const bool bVerbose) : m_bVerbose(bVerbose)
{
}

std::uint64_t TextProcess::calibration(std::istream &is, const bool bAllowOverlap, const bool bAcceptZero) const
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

void TextProcess::map_locate(std::istream &is, const bool bAllowOverlap, const bool bAllowOverflow)
{
    MapParser parser(bAllowOverlap,bAllowOverflow);
    MapParser::Coordinate rome {
                               MapParser::Angle{rome_raw_coordinates[0],rome_raw_coordinates[1]}
                               ,MapParser::Angle{rome_raw_coordinates[2],rome_raw_coordinates[3]}
                                };
    std::int64_t upperBound = static_cast<std::int64_t>(machine_range) * machine_range *60*60;
    std::int64_t conversion = this->conversion;

    auto inRange = [rome,upperBound,conversion](const MapParser::Coordinate& coord) {
        std::int64_t x = rome.latitude.toMinute() - coord.latitude.toMinute();
        std::int64_t y = rome.longitude.toMinute() - coord.longitude.toMinute();

        //Calculate range criteria with integer arithmetic
        //
        // sqrt(x**2+y**2)<range
        // km = arcminute*111/60
        // (x*x+y*y)*111*111/60/60 < range*range
        // (x*x+y*y)*111*111 < 60 * 60 *range*range
        // conversion = 111
        // upperBound = range*range*60*60
        // Adding up everything:

        return (x*x+y*y)*conversion*conversion < upperBound;
    };

    auto pipeline = std::views::istream<Line>(is)
                    | std::views::transform([&parser](const auto& line) {
                          return std::pair{
                              std::string_view{line.str},
                              parser.scan(line.str)
                          };
                      });

    std::ranges::for_each(pipeline, [this,&inRange](const auto& item) {
        if (m_bVerbose)
            std::cout<<item.first<<"\t";

        if (item.second) {
            std::cout<<*item.second;
            if (inRange(*item.second))
                std::cout<<" <In range>";
        }

        if (m_bVerbose || item.second)
            std::cout<<std::endl;

    });
}

} // namespace RainMachine
