#ifndef TEXTPROCESS_H
#define TEXTPROCESS_H

#include <iostream>
#include <string>
#include <cstdint>

namespace RainMachine {

class TextProcess
{
public:
    TextProcess(const bool bVerbose = true);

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

    std::uint64_t calibration(std::istream& is, const bool bAllowOverlap = true, const bool bAcceptZero = false);

private:
    bool m_bVerbose;

};

} // namespace RainMachine

#endif // TEXTPROCESS_H
