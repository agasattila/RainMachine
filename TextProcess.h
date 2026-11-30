#ifndef TEXTPROCESS_H
#define TEXTPROCESS_H

#include <iostream>
#include <string>
#include <array>
#include <cstdint>

namespace RainMachine {

/**
 * @brief Processes encoded calibration and geographical coordinate data.
 *
 * Provides stream-based processing with configurable parsing rules
 * and optional verbose output.
 */
class TextProcess
{
public:
    /**
     * @brief Constructs a text processor.
     * @param bVerbose Show input data alongside with result.
     */
    explicit TextProcess(const bool bVerbose = true);

    TextProcess(const TextProcess&) = delete;
    TextProcess(TextProcess&&) = delete;
    TextProcess& operator=(const TextProcess&) = delete;
    TextProcess& operator=(TextProcess&&) = delete;

    /**
     * @brief Line-based stream extraction helper.
     *
     * Enables line-by-line processing using std::views::istream
     * instead of the default whitespace-separated extraction.
     */
    struct Line {
        std::string str;

        friend std::istream& operator>>(std::istream& is, Line& line)
        {
            if (std::getline(is, line.str)) {

                // Handle Windows-style CRLF line endings.
                if (!line.str.empty() && line.str.back() == '\r')
                    line.str.pop_back();
            }

            if (is.bad() || (is.fail() && !is.eof()))
                throw std::ios_base::failure("File read error");

            return is;
        }
    };

    /**
     * @brief Decodes and accumulates calibration values.
     *
     * Extracts the first and last digit from each valid input line.
     * Digits may be represented numerically or spelled out.
     *
     * @param is Input stream containing encoded calibration data.
     * @param bAllowOverlap Allows overlapping digit patterns and
     *        reuse of a single digit (e.g. "twone" -> 21, "one" -> 11).
     * @param bAcceptZero Accepts both "0" and "zero" as valid digits.
     * @return Sum of all valid calibration values.
     */
    std::uint64_t calibration(std::istream& is, const bool bAllowOverlap = true, const bool bAcceptZero = false) const;

    /**
     * @brief Locates drought-affected regions and evaluates their
     *        reachability from the rain machine.
     *
     * Extracts geographical coordinates from encoded input lines
     * and evaluates them against the machine's operational range.
     *
     * @param is Input stream containing encoded geographical data.
     * @param bAllowOverlap Allows a single symbol to validate two
     *        adjacent coordinate values (e.g. "4157%1114").
     * @param bAllowOverflow Allows coordinate minute component overflow.
     */
    void map_locate(std::istream& is, const bool bAllowOverlap = true, const bool bAllowOverflow = false);

private:
    bool m_bVerbose; ///< Enables detailed processing output.

    /// Rome's coordinates: latitude and longitude in degrees and minutes.
    static constexpr std::array<int,4> rome_raw_coordinates{41,53,12,28};

     /// Maximum operational range of the rain machine in kilometers.
    static constexpr int machine_range = 2000;

    /// Simplified geographical conversion factor in kilometers per degree.
    static constexpr int conversion = 111;
};

} // namespace RainMachine

#endif // TEXTPROCESS_H
