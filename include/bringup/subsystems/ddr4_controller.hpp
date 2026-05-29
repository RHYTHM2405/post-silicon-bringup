#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "bringup/core/register_map.hpp"
#include "bringup/core/types.hpp"

namespace bringup {

struct Ddr4Timing {
    double tRCD_ns{15.0};
    double tRP_ns{15.0};
    double tRFC_ns{260.0};
    uint32_t cas_latency{15};
    uint32_t data_rate_mts{2400};
};

class Ddr4Controller {
public:
    Ddr4Controller(RegisterMap& regmap, Ddr4Timing timing = {});

    bool init_sequence();
    bool verify_mode_registers();
    bool check_refresh_timing(double measured_tRFC_ns);
    std::vector<TimingViolation> timing_violations() const;

private:
    RegisterMap& regmap_;
    Ddr4Timing timing_;
    std::vector<TimingViolation> violations_;
};

}  // namespace bringup
