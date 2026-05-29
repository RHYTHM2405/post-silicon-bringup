#pragma once

#include "bringup/core/bus_interface.hpp"

namespace bringup {

struct I2cTiming {
    double scl_period_ns{1000.0};   // 100 kHz default
    double setup_ns{250.0};
    double hold_ns{300.0};
};

class I2cBus : public IBus {
public:
    explicit I2cBus(I2cTiming timing = {});

    std::string name() const override { return "I2C"; }
    bool write(uint32_t device_addr, const std::vector<uint8_t>& data) override;
    bool read(uint32_t device_addr, size_t length, std::vector<uint8_t>& out) override;
    std::vector<TimingViolation> last_violations() const override;

    void set_measured_scl_period(double ns);
    void inject_contention(bool enable) { contention_ = enable; }

private:
    I2cTiming timing_;
    std::vector<TimingViolation> violations_;
    bool contention_{false};
};

}  // namespace bringup
