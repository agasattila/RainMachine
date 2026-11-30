#ifndef TEXTPROCESS_H
#define TEXTPROCESS_H

#include <iostream>
#include <string>
#include <array>
#include <cstdint>

namespace RainMachine {

class TextProcess
{
public:
    explicit TextProcess(const bool bVerbose = true);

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

    void map_locate(std::istream& is, const bool bAllowOverlap = true, const bool bAllowOverflow = false);

private:
    bool m_bVerbose;
    static constexpr std::array<int,4> romeRaw{41,53,12,28};
    static constexpr int machine_range = 2000;
    static constexpr int conversion = 111;
};

} // namespace RainMachine

#endif // TEXTPROCESS_H
