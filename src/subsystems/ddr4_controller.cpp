#include "bringup/subsystems/ddr4_controller.hpp"

namespace bringup {

Ddr4Controller::Ddr4Controller(RegisterMap& regmap, Ddr4Timing timing)
    : regmap_(regmap), timing_(timing) {}

bool Ddr4Controller::init_sequence() {
    violations_.clear();
    try {
        regmap_.write_field("DDR_INIT_START", 1);
        uint32_t done = regmap_.read_field("DDR_INIT_DONE");
        return done == 1;
    } catch (...) {
        return false;
    }
}

bool Ddr4Controller::verify_mode_registers() {
    try {
        uint32_t mr0 = regmap_.read_field("DDR_MR0");
        return (mr0 & 0xFF) == timing_.cas_latency;
    } catch (...) {
        return false;
    }
}

bool Ddr4Controller::check_refresh_timing(double measured_tRFC_ns) {
    violations_.clear();
    if (measured_tRFC_ns < timing_.tRFC_ns) {
        violations_.push_back(
            {"DDR4", "tRFC", measured_tRFC_ns, timing_.tRFC_ns});
        return false;
    }
    return true;
}

std::vector<TimingViolation> Ddr4Controller::timing_violations() const {
    return violations_;
}

}  // namespace bringup
