#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
#include <regex>
#include <cstdint>

#include "sparta/utils/SpartaException.hpp"


namespace olympia_mss
{
    struct MappedDevice
    {
        uint64_t start_addr = 0;
        uint32_t size = 0;
        uint32_t latency_cycles = 0;
        uint32_t max_outstanding_transaction = 0;
        std::string name;

        // to compare two devices
        bool operator<=>(const MappedDevice& other) const = default;
    };

    std::istream& operator>>(std::istream& is, MappedDevice& md);
    std::ostream& operator<<(std::ostream& os, const MappedDevice& md);
}
