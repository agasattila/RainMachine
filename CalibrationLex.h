#ifndef CALIBRATIONLEX_H
#define CALIBRATIONLEX_H

#include <string>
#include <string_view>
#include <array>
#include <vector>
#include <optional>

namespace RainMachine {

/**
 * @brief Lightweight lexical analyzer for the calibration file format.
 *
 * Scans a string representing a line of the calibration file and returns
 * the first recognized digit as a Token, whether represented numerically
 * or spelled out. Scanning is supported in both forward and reverse directions.
 *
 * Instead of relying on std::regex, this implementation uses a simple
 * partitioning algorithm designed to minimize memory overhead and improve
 * cache locality.
 *
 * The worst-case time complexity is O(n * l), where n is the input length
 * and l is the maximum pattern length. For the given fixed pattern set,
 * the algorithm runs in O(n) time.
 *
 * The corresponding numeric value is obtained directly upon matching
 * a pattern, eliminating the need for a separate conversion step.
 */
class CalibrationLex
{
public:
    /**
     * @brief Scanning direction.
     */
    enum Mode {eForward, eReverse};

    /**
     * @brief Represents a recognized digit in the input string.
     */
    struct Token {
        unsigned int value; ///< Numeric value of the recognized digit.
        size_t pos;         ///< Starting position in the original input string.
        size_t length;      ///< Length of the matched character sequence.
    };

    /**
     * @brief Optional token representing the result of a scan.
     */
    typedef std::optional<Token> Token_t;

    /**
     * @brief Constructs a calibration lexical analyzer.
     *
     * @param bAcceptZero Whether to recognize zero in both numeric
     *        ('0') and spelled-out ("zero") forms.
     *        Disabled by default.
     */
    explicit CalibrationLex(const bool bAcceptZero = false);

    CalibrationLex(const CalibrationLex&) = delete;
    CalibrationLex(CalibrationLex&&) = delete;
    CalibrationLex& operator=(const CalibrationLex&) = delete;
    CalibrationLex& operator=(CalibrationLex&&) = delete;


    /**
     * @brief Finds the first digit in the specified scanning direction.
     *
     * Recognizes both numeric and spelled-out digits. Numeric digit
     * recognition takes precedence over pattern matching.
     *
     * Regardless of the scanning direction, the returned token's position
     * refers to the beginning of the matched sequence in the original
     * input string.
     *
     * @param s Input string to scan.
     * @param mode Scanning direction. Defaults to eForward.
     * @return The recognized token, or std::nullopt if no digit is found.
     */
    Token_t scan(const std::string& s, const Mode = eForward);

private:
    static constexpr std::array<std::string_view, 10> m_patterns {
        "zero",
        "one",
        "two",
        "three",
        "four",
        "five",
        "six",
        "seven",
        "eight",
        "nine"
    };

    struct Pattern {
        const std::string_view *str;
        unsigned int idx;
    };

    bool isDigit(char c, unsigned int &value) const;

    std::vector<Pattern> m_patternCanditates;
    const char m_firstDigit;
};

} // namespace RainMachine

#endif // CALIBRATIONLEX_H
