#include "CalibrationParser.h"
#include "CalibrationLex.h"

namespace RainMachine {

CalibrationParser::CalibrationParser(const bool bAllowOverlap, const bool bAcceptZero)
    : m_bAllowOverlap(bAllowOverlap)
{
    m_pLex.reset(new CalibrationLex(bAcceptZero));
}

CalibrationParser::~CalibrationParser() = default;

CalibrationParser::Result_t CalibrationParser::scan(const std::string &line) const
{
    CalibrationLex::Token_t leftDigit = m_pLex->scan(line);
    CalibrationLex::Token_t rightDigit = m_pLex->scan(line,CalibrationLex::eReverse);

    if (!leftDigit.has_value() || !rightDigit.has_value())
        return {};

    if (!m_bAllowOverlap) {
        if (leftDigit.value().pos + leftDigit.value().length > rightDigit.value().pos)
            return {};
    }

    return leftDigit.value().value*10 + rightDigit.value().value;
}

} // namespace RainMachine
