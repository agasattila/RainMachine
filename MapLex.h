#ifndef MAPLEX_H
#define MAPLEX_H

#include <functional>
#include <string>
#include <string_view>
#include <optional>
#include <vector>
#include <optional>
#include <ostream>


namespace RainMachine {

/**
 * @brief Lexical analyzer for encoded geographical coordinates.
 *
 * Extracts four-digit angles adjacent to valid symbols.
 * Supports customizable symbol validation and optional pattern overlap.
 *
 * A manual scanner is used instead of std::regex to provide explicit
 * control over pattern boundaries, overlapping matches and input traversal.
 */
class MapLex
{
public:
    /**
     * @brief Predicate used to provide override to identify valid symbols.
     *
     * Returns true if the given character is accepted as a symbol.
     */
    typedef std::function<bool(char /* symbol */)> symbol_t;

    /**
     * @brief Represents an angular coordinate in degrees and arcminutes.
     *
     * Supports comparison, conversion to total arcminutes and
     * formatted stream output.
     */
    class Angle {
        friend class MapLex;
    public:
        Angle();

        /**
         * @brief Constructs an angle from degrees and minutes.
         * @param degree Degree component.
         * @param minute Arcminute component.
         * @throws std::range_eror
         */
        explicit Angle(const int degree, const int minute);
        auto operator<=>(const Angle&) const = default;

        int toMinute() const;

        friend std::ostream& operator<<(std::ostream& os, const Angle& angle) {
            os << angle.m_degree << "°"<<angle.m_minute<<"'";
            return os;
        }

    private:
        void check();
        int m_degree;
        int m_minute;
    };

    using AngleVector = std::vector<Angle>;

    /**
     * @brief Constructs a configurable lexical analyzer.
     * @param bOverlapAllowed Allows two consecutive angles to share
     *        a common symbol (e.g. 4157*1114).
     * @param bOverflowAllowed Accepts an arcminute higher than 59 and converts it to degree
     * @param symbol Predicate defining valid symbols.
     */
    explicit MapLex(bool bOverlapAllowed = true, bool bOverflowAllowed = false, symbol_t symbol = symbolsDefault);

    MapLex(const MapLex&) = delete;
    MapLex(MapLex&&) = delete;
    MapLex& operator=(const MapLex&) = delete;
    MapLex& operator=(MapLex&&) = delete;

    /**
     * @brief Extracts valid angles from an encoded string.
     *
     * Recognizes both symbol-prefixed and symbol-suffixed
     * four-digit angle representations.
     *
     * @param str Input string to scan.
     * @return Vector of valid angles in their original encounter order.
     *         An empty vector indicates that no valid angles were found.
     */
    AngleVector scan(const std::string& str) const;

private:
    static bool isDigit(const char c);
    static bool symbolsDefault(const char c);

    /**
     * @brief Parses a four-digit angle in DDMM format.
     * @return Parsed angle, or std::nullopt if the input is invalid.
     */
    std::optional<Angle> parseAngle(std::string_view from) const;

    symbol_t m_symbol;
    const bool m_bOverlapAllowed;
    const bool m_bOverflowAllowed;
};

} // namespace RainMachine

#endif // MAPLEX_H
