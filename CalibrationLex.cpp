#include "CalibrationLex.h"

#include <stdexcept>

namespace RainMachine {

CalibrationLex::CalibrationLex(const bool bAcceptZero)
    : m_firstDigit(bAcceptZero ? '0' : '1')
{
    const unsigned int firstIdx = bAcceptZero ? 0 : 1;

    m_patternCanditates.reserve(m_patterns.size() - firstIdx);

    for (unsigned int idx = firstIdx; idx < m_patterns.size(); ++idx) {
        m_patternCanditates.push_back({&m_patterns[idx], idx});
    }
}

bool CalibrationLex::isDigit(char c,unsigned int& value) const
{
    const bool b = m_firstDigit <= c && c <= '9';
    if (b) {
        value = static_cast<unsigned int>(c - '0');
    }
    return b;
}

std::optional<CalibrationLex::Token> CalibrationLex::scan(const std::string &s, const Mode eMode)
{
    const size_t length = s.size();
    unsigned int value = 0;

    if (eForward == eMode) {
        for(size_t i=0;i<length;++i) {

            const char c = s[i];

            //Digit is immediately accepted
            if (isDigit(c,value)) {
                return Token{value,i,1};
            }

            size_t partitionIdx = m_patternCanditates.size();
            for(size_t k=0;i<length-k;++k) {

                size_t patternIdx = 0;
                while(patternIdx < partitionIdx) {

                    Pattern& pattern = m_patternCanditates[patternIdx];
                    const std::string_view& patternStr = *pattern.str;
                    const size_t patternStrPos = k;
                    const size_t sIdx = i + k;

                    //Not matching patterns are swapped to the end of vector
                    if (patternStr[patternStrPos] != s[sIdx]) {
                        --partitionIdx;
                        std::swap(pattern,m_patternCanditates[partitionIdx]);
                    } else {
                        //A fully matched pattern is accepted and tokenized
                        if (k == patternStr.size()-1) {
                            return Token{pattern.idx,i,patternStr.length()};
                        }
                        else //When more patterns are still in game (eg. on 't' for two and three)
                            ++patternIdx;
                    }
                }

                if (0 == partitionIdx)
                    break;
            }
        }
    } else {
        throw std::invalid_argument("Reverse direction not implemented yet.");
    }

    return {};
}

} // namespace RainMachine
