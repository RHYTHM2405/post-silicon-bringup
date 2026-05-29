#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace bringup {

class JtagAdapter {
public:
    bool connect(const std::string& tap_id);
    void shift_ir(uint32_t instruction);
    std::vector<uint8_t> shift_dr(const std::vector<uint8_t>& tdi);
    uint32_t read_register_via_debug_port(uint32_t system_addr);
    void write_register_via_debug_port(uint32_t system_addr, uint32_t value);

private:
    bool connected_{false};
    std::string tap_id_;
};

}  // namespace bringup
