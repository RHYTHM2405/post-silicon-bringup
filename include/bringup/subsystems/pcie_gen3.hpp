#pragma once

#include <string>
#include <vector>

#include "bringup/core/register_map.hpp"
#include "bringup/core/types.hpp"

namespace bringup {

struct PcieGen3Constraints {
    double t_lp_ns{8.0};
    double t_cfg_ready_ms{100.0};
    uint32_t max_link_width{16};
    uint32_t target_link_speed{3};  // Gen3
};

class PcieGen3Subsystem {
public:
    explicit PcieGen3Subsystem(RegisterMap& regmap, PcieGen3Constraints constraints = {});

    bool verify_link_training();
    bool check_ltssm_state(uint32_t expected_state);
    std::vector<TimingViolation> timing_violations() const;

private:
    RegisterMap& regmap_;
    PcieGen3Constraints constraints_;
    std::vector<TimingViolation> violations_;
};

}  // namespace bringup
