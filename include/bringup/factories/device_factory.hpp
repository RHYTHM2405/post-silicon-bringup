#pragma once

#include <memory>
#include <string>

#include "bringup/buses/i2c_bus.hpp"
#include "bringup/buses/jtag_adapter.hpp"
#include "bringup/buses/spi_bus.hpp"
#include "bringup/core/bus_interface.hpp"
#include "bringup/core/register_map.hpp"

namespace bringup {

enum class BusType { I2C, SPI, JTAG };

class DeviceFactory {
public:
    static std::unique_ptr<IBus> create_bus(BusType type);
    static std::unique_ptr<JtagAdapter> create_jtag(const std::string& tap_id);
    static RegisterMap create_soc_register_map(const std::string& databook_json_path);
};

}  // namespace bringup
