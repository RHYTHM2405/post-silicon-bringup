#pragma once

#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "bringup/core/types.hpp"

namespace bringup {

struct RegisterField {
    std::string name;
    RegAddr offset{0};
    uint8_t bit_low{0};
    uint8_t bit_high{0};
    RegValue reset_value{0};
    bool read_only{false};
};

struct RegisterDefinition {
    std::string block_name;
    RegAddr base_address{0};
    std::vector<RegisterField> fields;
};

class RegisterMap {
public:
    explicit RegisterMap(std::string soc_name);

    void load_block(const RegisterDefinition& block);
    RegValue read(RegAddr absolute_addr) const;
    void write(RegAddr absolute_addr, RegValue value);
    RegValue read_modify_write(RegAddr absolute_addr, RegValue mask, RegValue value);
    RegValue read_field(const std::string& field_name) const;
    void write_field(const std::string& field_name, RegValue value);

    void set_backend(std::function<RegValue(RegAddr)> reader,
                     std::function<void(RegAddr, RegValue)> writer);

    const std::map<std::string, RegisterField>& fields() const { return fields_by_name_; }

private:
    std::string soc_name_;
    std::map<std::string, RegisterField> fields_by_name_;
    std::map<RegAddr, RegValue> simulated_storage_;
    std::function<RegValue(RegAddr)> hw_read_;
    std::function<void(RegAddr, RegValue)> hw_write_;

    std::optional<RegisterField> find_field(const std::string& name) const;
    RegAddr field_address(const RegisterField& field) const;
};

}  // namespace bringup
