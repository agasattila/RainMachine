#ifndef CALIBRATIONPARSER_H
#define CALIBRATIONPARSER_H

#include <memory>
#include <optional>

namespace RainMachine {

class CalibrationLex;

/**
 * @brief Parser for calibration file entries.
 *
 * Extracts the first and last recognized digits from an input line
 * and combines them into a two-digit calibration value.
 * Supports configurable handling of overlapping patterns and zero recognition.
 */
class CalibrationParser
{
public:
    /**
     * @brief Constructs a calibration parser.
     *
     * @param bAllowOverlap Allow overlapping digit patterns. (eg.: "one" => 11, "twone" => 21)
     * @param bAcceptZero Recognize both numeric and spelled-out zero.
     */
    explicit CalibrationParser(const bool bAllowOverlap = true, const bool bAcceptZero = false);
    ~CalibrationParser();

    CalibrationParser(const CalibrationParser&) = delete;
    CalibrationParser(CalibrationParser&&) = delete;
    CalibrationParser& operator=(const CalibrationParser&) = delete;
    CalibrationParser& operator=(CalibrationParser&&) = delete;

    typedef std::optional<unsigned int> Result_t;

    /**
     * @brief Extracts the calibration value from an input line.
     *
     * @param line Input string to parse.
     * @return The calibration value, or std::nullopt if no digit is found.
     */
    Result_t scan(const std::string& line) const;

private:
    const bool m_bAllowOverlap;
    std::unique_ptr<CalibrationLex> m_pLex;
};

} // namespace RainMachine

#endif // CALIBRATIONPARSER_H
