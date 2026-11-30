#include "MapParser.h"

namespace RainMachine {

MapParser::MapParser(bool bOverlapAllowed, bool bOverflowAllowed)
    : m_pMapLex(new MapLex(bOverlapAllowed,bOverflowAllowed))
{
}

MapParser::Result_t MapParser::scan(const std::string &str) const
{
    MapLex::AngleVector angles = m_pMapLex->scan(str);
    if (angles.size() != 2) {
        return {};
    } else {
        return Coordinate({angles[0],angles[1]});
    }
}

} // namespace RainMachine
