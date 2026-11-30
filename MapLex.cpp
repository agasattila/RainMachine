#include "MapLex.h"

namespace RainMachine {

bool MapLex::isDigit(const char c)
{
    return ('0' <= c) && (c <= '9');
}

bool MapLex::symbolsDefault(const char c)
{
    return !isDigit(c) && c != '.';
}

MapLex::MapLex(bool bOverlapAllowed, bool bOverflowAllowed, symbol_t symbol) :
    m_symbol(symbol), m_bOverlapAllowed(bOverlapAllowed), m_bOverflowAllowed(bOverflowAllowed)
{

}

std::vector<MapLex::Angle> MapLex::scan(const std::string &str) const
{
    std::vector<Angle> result;
    std::string_view canditate;

    const size_t length = str.length();
    const size_t search_end = length > 4 ? length - 4 : 0;
    size_t i = 0;
    while(i < search_end) {

        if (m_symbol(str[i])) { // pattern: <symbol,4 digit>
            canditate = {str.data() + i + 1, 4};
            std::optional<Angle> angle = parseAngle(canditate);
            if (angle.has_value() && (i + 5 == length || !isDigit(str[i+5]))) {
                i+=5;
                result.push_back(angle.value());
                continue;
            }
        }
        else if (isDigit(str[i])
                 && (i == 0 || !isDigit(str[i - 1]))) { // pattern: <4 digit,symbol>
            canditate = {str.data() + i, 4};
            std::optional<Angle> angle = parseAngle(canditate);
            if (angle.has_value() && !isDigit(str[i+4]) && m_symbol(str[i+4])) {
                if (m_bOverlapAllowed) // allow <4 digit,symbol,4 digit> pattern
                    i+=4;
                else
                    i+=5;
                result.push_back(angle.value());
                continue;
            }
        }

        ++i;

    }

    return result;
}

std::optional<MapLex::Angle> MapLex::parseAngle(std::string_view from) const
{
    Angle coordinate; //0,0

    if (from.length() != 4)
        return {};

    for(int i=0;i<2;++i) {
        const char c = from[i];
        if (isDigit(c)) {
            coordinate.m_degree = coordinate.m_degree * 10 + c - '0';
        } else {
            return {};
        }
    }

    for(int i=2;i<4;++i) {
        const char c = from[i];
        if (isDigit(c)) {
            coordinate.m_minute = coordinate.m_minute * 10 + c - '0';
        } else {
            return {};
        }
    }

    if (coordinate.m_minute > 59) {
        if (m_bOverflowAllowed) {
            coordinate.m_degree+=coordinate.m_minute / 60;
            coordinate.m_minute=coordinate.m_minute % 60;
        } else {
            return {};
        }
    }
    return coordinate;
}

MapLex::Angle::Angle() : m_degree(0),m_minute(0)
{
}

MapLex::Angle::Angle(const int degree, const int minute) : m_degree(degree), m_minute(minute)
{
    check();
}

int MapLex::Angle::toMinute() const
{
    return 60 * m_degree + m_minute;
}

void MapLex::Angle::check()
{
    if ((m_minute < 0) || (m_minute > 59) || (m_degree < 0))
        throw std::range_error("minute must be within [0,59], degree must be positive");
}


} // namespace RainMachine
