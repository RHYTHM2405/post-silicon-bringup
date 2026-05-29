#include "bringup/buses/jtag_adapter.hpp"

namespace bringup {

bool JtagAdapter::connect(const std::string& tap_id) {
    tap_id_ = tap_id;
    connected_ = true;
    return true;
}

void JtagAdapter::shift_ir(uint32_t instruction) {
    (void)instruction;
}

std::vector<uint8_t> JtagAdapter::shift_dr(const std::vector<uint8_t>& tdi) {
    return tdi;
}

uint32_t JtagAdapter::read_register_via_debug_port(uint32_t system_addr) {
    (void)system_addr;
    return connected_ ? 0u : 0xFFFFFFFFu;
}

void JtagAdapter::write_register_via_debug_port(uint32_t system_addr, uint32_t value) {
    (void)system_addr;
    (void)value;
}

}  // namespace bringup
