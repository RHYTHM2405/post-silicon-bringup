#include <iostream>
#include <map>
#include <string>

#include "bringup/buses/i2c_bus.hpp"
#include "bringup/buses/spi_bus.hpp"
#include "bringup/core/test_runner.hpp"
#include "bringup/factories/device_factory.hpp"
#include "bringup/subsystems/ddr4_controller.hpp"
#include "bringup/subsystems/memory_verifier.hpp"
#include "bringup/subsystems/pcie_gen3.hpp"

namespace {

const char* status_str(bringup::TestStatus s) {
    switch (s) {
        case bringup::TestStatus::Pass:
            return "PASS";
        case bringup::TestStatus::Fail:
            return "FAIL";
        case bringup::TestStatus::Skip:
            return "SKIP";
        case bringup::TestStatus::Error:
            return "ERROR";
    }
    return "?";
}

void print_results(const std::vector<bringup::TestResult>& results) {
    for (const auto& r : results) {
        std::cout << "[" << status_str(r.status) << "] " << r.name;
        if (!r.message.empty()) {
            std::cout << " — " << r.message;
        }
        std::cout << " (" << r.duration_ms << " ms)\n";
    }
}

}  // namespace

int main() {
    std::cout << "Post-Silicon Bring-Up Validation Framework\n";
    std::cout << "==========================================\n";

    auto regmap = bringup::DeviceFactory::create_soc_register_map("config/soc_registers.json");
    auto jtag = bringup::DeviceFactory::create_jtag("tap.custom_soc");

    auto i2c = bringup::DeviceFactory::create_bus(bringup::BusType::I2C);
    auto spi = bringup::DeviceFactory::create_bus(bringup::BusType::SPI);

    bringup::PcieGen3Subsystem pcie(regmap, {});
    bringup::Ddr4Controller ddr(regmap, {});

    std::map<uint64_t, uint32_t> mem;
    auto mem_read = [&mem](uint64_t addr) -> uint32_t {
        return mem[addr];
    };
    auto mem_write = [&mem](uint64_t addr, uint32_t value) {
        mem[addr] = value;
    };
    bringup::MemoryVerifier verifier(mem_read, mem_write, 0x80000000, 256);

    auto subject = std::make_shared<bringup::Subject>();
    subject->attach(std::make_shared<bringup::LoggingObserver>());

    bringup::TestRunner runner(subject);

    runner.add_test("pcie_link_training", [&]() {
        bringup::TestResult r;
        r.status = pcie.verify_link_training() ? bringup::TestStatus::Pass
                                               : bringup::TestStatus::Fail;
        if (r.status == bringup::TestStatus::Fail) {
            r.message = "PCIe Gen3 LTSSM / link check failed";
        }
        return r;
    });

    runner.add_test("ddr4_init", [&]() {
        bringup::TestResult r;
        bool ok = ddr.init_sequence() && ddr.verify_mode_registers();
        r.status = ok ? bringup::TestStatus::Pass : bringup::TestStatus::Fail;
        return r;
    });

    runner.add_test("i2c_sensor_probe", [&]() {
        bringup::TestResult r;
        auto* bus = dynamic_cast<bringup::I2cBus*>(i2c.get());
        if (bus) {
            bus->set_measured_scl_period(1100.0);
        }
        std::vector<uint8_t> payload{0x01, 0x02};
        r.status = i2c->write(0x48, payload) ? bringup::TestStatus::Pass : bringup::TestStatus::Fail;
        return r;
    });

    runner.add_test("spi_flash_id", [&]() {
        bringup::TestResult r;
        std::vector<uint8_t> id;
        r.status = spi->read(0, 3, id) ? bringup::TestStatus::Pass : bringup::TestStatus::Fail;
        return r;
    });

    runner.add_test("memory_march", [&]() {
        return verifier.march_c_minus();
    });

    runner.add_test("jtag_idcode", [&]() {
        bringup::TestResult r;
        uint32_t val = jtag->read_register_via_debug_port(0x40000000);
        r.status = (val != 0xFFFFFFFFu) ? bringup::TestStatus::Pass : bringup::TestStatus::Fail;
        return r;
    });

    auto results = runner.run_interrupt_driven(100);
    print_results(results);

    int failures = 0;
    for (const auto& r : results) {
        if (r.status == bringup::TestStatus::Fail || r.status == bringup::TestStatus::Error) {
            ++failures;
        }
    }
    return failures > 0 ? 1 : 0;
}
