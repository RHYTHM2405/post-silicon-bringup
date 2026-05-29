#include "bringup/buses/i2c_bus.hpp"

namespace bringup {

I2cBus::I2cBus(I2cTiming timing) : timing_(timing) {}

void I2cBus::set_measured_scl_period(double ns) {
    violations_.clear();
    if (ns < timing_.scl_period_ns * 0.9) {
        violations_.push_back(
            {"I2C", "SCL", ns, timing_.scl_period_ns});
    }
}

bool I2cBus::write(uint32_t device_addr, const std::vector<uint8_t>& data) {
    violations_.clear();
    (void)device_addr;
    if (contention_) {
        violations_.push_back({"I2C", "SDA_ARB", 0.0, 1.0});
        return false;
    }
    return !data.empty();
}

bool I2cBus::read(uint32_t device_addr, size_t length, std::vector<uint8_t>& out) {
    violations_.clear();
    (void)device_addr;
    out.assign(length, 0);
    return length > 0;
}

std::vector<TimingViolation> I2cBus::last_violations() const {
    return violations_;
}

}  // namespace bringup
