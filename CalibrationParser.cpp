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

    if (!leftDigit || !rightDigit)
        return {};

    if (!m_bAllowOverlap) {
        if (leftDigit->pos + leftDigit->length > rightDigit->pos)
            return {};
    }

    return leftDigit->value*10 + rightDigit->value;
}

} // namespace RainMachine
