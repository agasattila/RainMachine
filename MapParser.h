#ifndef MAPPARSER_H
#define MAPPARSER_H

#include "MapLex.h"
#include <memory>
#include <optional>
#include <ostream>

namespace RainMachine {

/**
 * @brief Parser for encoded geographical coordinates.
 *
 * Uses MapLex to extract individual angles and combines them
 * into a geographical coordinate consisting of latitude and longitude.
 */
class MapParser
{
public:
    using Angle=MapLex::Angle;

    /**
     * @brief Represents a geographical coordinate.
     */
    struct Coordinate {
        Angle latitude;
        Angle longitude;

        friend std::ostream& operator<<(std::ostream& os, const Coordinate& pos) {
            os << pos.latitude << " "<<pos.longitude;
            return os;
        }
    };

    /**
     * @brief Result of a coordinate parsing operation.
     *
     * Contains a valid coordinate or std::nullopt if parsing fails.
     */
    typedef std::optional<Coordinate> Result_t;

    /**
     * @brief Constructs a geographical coordinate parser.
     * @param bOverlapAllowed Allows consecutive angles to share
     *        a common symbol during lexical analysis.
     * @param bOverflowAllowed Accepts an arcminute higher than 59 and converts it to degree
     */
    explicit MapParser(bool bOverlapAllowed = true, bool bOverflowAllowed = false);

    MapParser(const MapParser&) = delete;
    MapParser(MapParser&&) = delete;
    MapParser& operator=(const MapParser&) = delete;
    MapParser& operator=(MapParser&&) = delete;

    /**
     * @brief Extracts a geographical coordinate from an encoded string.
     *
     * Performs lexical analysis and validates the extracted angles
     * as a latitude-longitude pair.
     *
     * @param str Input string containing encoded geographical data.
     * @return Parsed coordinate, or std::nullopt if the input
     *         does not contain a valid coordinate pair.
     */
    Result_t scan(const std::string& str) const;
private:
    std::unique_ptr<MapLex> m_pMapLex;
};

} // namespace RainMachine

#endif // MAPPARSER_H
