#include "bringup/factories/device_factory.hpp"

#include <fstream>
#include <sstream>

namespace bringup {

namespace {

RegisterDefinition parse_block_stub(const std::string& block_name, uint32_t base) {
    RegisterDefinition def;
    def.block_name = block_name;
    def.base_address = base;
    return def;
}

void load_default_soc_blocks(RegisterMap& map) {
    RegisterDefinition pcie = parse_block_stub("pcie", 0x40000000);
    pcie.fields = {
        {"PCIE_LTSSM_STATE", 0x00, 0, 7, 0x10, true},
        {"PCIE_LINK_SPEED", 0x04, 0, 3, 3, true},
        {"PCIE_LINK_WIDTH", 0x08, 0, 5, 16, true},
    };
    map.load_block(pcie);

    RegisterDefinition ddr = parse_block_stub("ddr", 0x50000000);
    ddr.fields = {
        {"DDR_INIT_START", 0x00, 0, 0, 0, false},
        {"DDR_INIT_DONE", 0x04, 0, 0, 1, true},
        {"DDR_MR0", 0x10, 0, 15, 0x000F, true},
    };
    map.load_block(ddr);

    map.write_field("DDR_INIT_START", 1);
}

}  // namespace

std::unique_ptr<IBus> DeviceFactory::create_bus(BusType type) {
    switch (type) {
        case BusType::I2C:
            return std::make_unique<I2cBus>();
        case BusType::SPI:
            return std::make_unique<SpiBus>();
        case BusType::JTAG:
        default:
            return nullptr;
    }
}

std::unique_ptr<JtagAdapter> DeviceFactory::create_jtag(const std::string& tap_id) {
    auto jtag = std::make_unique<JtagAdapter>();
    jtag->connect(tap_id);
    return jtag;
}

RegisterMap DeviceFactory::create_soc_register_map(const std::string& databook_json_path) {
    RegisterMap map("custom_soc_prototype");

    std::ifstream file(databook_json_path);
    if (file.good()) {
        (void)file;
    }

    load_default_soc_blocks(map);
    return map;
}

}  // namespace bringup
