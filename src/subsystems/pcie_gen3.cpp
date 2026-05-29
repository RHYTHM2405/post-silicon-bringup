#include "bringup/subsystems/pcie_gen3.hpp"

namespace bringup {

PcieGen3Subsystem::PcieGen3Subsystem(RegisterMap& regmap, PcieGen3Constraints constraints)
    : regmap_(regmap), constraints_(constraints) {}

bool PcieGen3Subsystem::verify_link_training() {
    violations_.clear();
    try {
        uint32_t ltssm = regmap_.read_field("PCIE_LTSSM_STATE");
        uint32_t link_speed = regmap_.read_field("PCIE_LINK_SPEED");
        uint32_t link_width = regmap_.read_field("PCIE_LINK_WIDTH");

        if (ltssm != 0x10) {  // L0
            violations_.push_back(
                {"PCIe", "LTSSM", static_cast<double>(ltssm), 16.0});
            return false;
        }
        if (link_speed < constraints_.target_link_speed) {
            return false;
        }
        if (link_width > constraints_.max_link_width) {
            return false;
        }
        return true;
    } catch (...) {
        return false;
    }
}

bool PcieGen3Subsystem::check_ltssm_state(uint32_t expected_state) {
    try {
        return regmap_.read_field("PCIE_LTSSM_STATE") == expected_state;
    } catch (...) {
        return false;
    }
}

std::vector<TimingViolation> PcieGen3Subsystem::timing_violations() const {
    return violations_;
}

}  // namespace bringup
