#include <cassert>
#include <iostream>

#include "bringup/buses/i2c_bus.hpp"
#include "bringup/core/register_map.hpp"
#include "bringup/factories/device_factory.hpp"
#include "bringup/subsystems/memory_verifier.hpp"

int main() {
    bringup::RegisterMap map("test_soc");
    bringup::RegisterDefinition block{"test", 0x1000, {}};
    block.fields.push_back({"CTRL", 0, 0, 7, 0x5A, false});
    map.load_block(block);

    map.write_field("CTRL", 0x12);
    assert(map.read_field("CTRL") == 0x12);

    bringup::I2cBus i2c;
    i2c.inject_contention(true);
    std::vector<uint8_t> data{1};
    assert(!i2c.write(0x50, data));
    assert(!i2c.last_violations().empty());

    std::map<uint64_t, uint32_t> backing;
    bringup::MemoryVerifier mv(
        [&backing](uint64_t a) { return backing[a]; },
        [&backing](uint64_t a, uint32_t v) { backing[a] = v; },
        0, 64);
    auto result = mv.checkerboard();
    assert(result.status == bringup::TestStatus::Pass);

    auto soc = bringup::DeviceFactory::create_soc_register_map("");
    assert(soc.read_field("PCIE_LTSSM_STATE") == 0x10);

    std::cout << "All unit tests passed.\n";
    return 0;
}
