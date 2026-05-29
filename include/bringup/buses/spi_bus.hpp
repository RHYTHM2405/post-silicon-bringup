#pragma once

#include "bringup/core/bus_interface.hpp"

namespace bringup {

struct SpiTiming {
    double sclk_period_ns{100.0};
    double csn_setup_ns{20.0};
    double csn_hold_ns{20.0};
};

class SpiBus : public IBus {
public:
    explicit SpiBus(SpiTiming timing = {});

    std::string name() const override { return "SPI"; }
    bool write(uint32_t device_addr, const std::vector<uint8_t>& data) override;
    bool read(uint32_t device_addr, size_t length, std::vector<uint8_t>& out) override;
    std::vector<TimingViolation> last_violations() const override;

    void set_measured_sclk_period(double ns);

private:
    SpiTiming timing_;
    std::vector<TimingViolation> violations_;
};

}  // namespace bringup
