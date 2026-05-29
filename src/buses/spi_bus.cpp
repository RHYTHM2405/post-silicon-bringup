#include "bringup/buses/spi_bus.hpp"

namespace bringup {

SpiBus::SpiBus(SpiTiming timing) : timing_(timing) {}

void SpiBus::set_measured_sclk_period(double ns) {
    violations_.clear();
    if (ns < timing_.sclk_period_ns) {
        violations_.push_back(
            {"SPI", "SCLK", ns, timing_.sclk_period_ns});
    }
}

bool SpiBus::write(uint32_t device_addr, const std::vector<uint8_t>& data) {
    violations_.clear();
    (void)device_addr;
    return !data.empty();
}

bool SpiBus::read(uint32_t device_addr, size_t length, std::vector<uint8_t>& out) {
    violations_.clear();
    (void)device_addr;
    out.assign(length, 0xFF);
    return length > 0;
}

std::vector<TimingViolation> SpiBus::last_violations() const {
    return violations_;
}

}  // namespace bringup
