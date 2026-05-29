#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "bringup/core/types.hpp"

namespace bringup {

class IBus {
public:
    virtual ~IBus() = default;
    virtual std::string name() const = 0;
    virtual bool write(uint32_t device_addr, const std::vector<uint8_t>& data) = 0;
    virtual bool read(uint32_t device_addr, size_t length, std::vector<uint8_t>& out) = 0;
    virtual std::vector<TimingViolation> last_violations() const = 0;
};

}  // namespace bringup
