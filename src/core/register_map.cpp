#include "bringup/core/register_map.hpp"

#include <stdexcept>

namespace bringup {

RegisterMap::RegisterMap(std::string soc_name) : soc_name_(std::move(soc_name)) {}

void RegisterMap::load_block(const RegisterDefinition& block) {
    for (const auto& field : block.fields) {
        RegisterField f = field;
        f.offset = block.base_address + field.offset;
        fields_by_name_[field.name] = f;
        simulated_storage_[f.offset] = field.reset_value;
    }
}

void RegisterMap::set_backend(std::function<RegValue(RegAddr)> reader,
                              std::function<void(RegAddr, RegValue)> writer) {
    hw_read_ = std::move(reader);
    hw_write_ = std::move(writer);
}

RegValue RegisterMap::read(RegAddr absolute_addr) const {
    if (hw_read_) {
        return hw_read_(absolute_addr);
    }
    auto it = simulated_storage_.find(absolute_addr);
    if (it == simulated_storage_.end()) {
        return 0;
    }
    return it->second;
}

void RegisterMap::write(RegAddr absolute_addr, RegValue value) {
    if (hw_write_) {
        hw_write_(absolute_addr, value);
        return;
    }
    simulated_storage_[absolute_addr] = value;
}

RegValue RegisterMap::read_modify_write(RegAddr absolute_addr, RegValue mask, RegValue value) {
    RegValue current = read(absolute_addr);
    RegValue updated = (current & ~mask) | (value & mask);
    write(absolute_addr, updated);
    return updated;
}

std::optional<RegisterField> RegisterMap::find_field(const std::string& name) const {
    auto it = fields_by_name_.find(name);
    if (it == fields_by_name_.end()) {
        return std::nullopt;
    }
    return it->second;
}

RegAddr RegisterMap::field_address(const RegisterField& field) const {
    return field.offset;
}

RegValue RegisterMap::read_field(const std::string& field_name) const {
    auto field = find_field(field_name);
    if (!field) {
        throw std::runtime_error("Unknown register field: " + field_name);
    }
    RegValue raw = read(field_address(*field));
    uint8_t width = field->bit_high - field->bit_low + 1;
    RegValue mask = (width >= 32) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return (raw >> field->bit_low) & mask;
}

void RegisterMap::write_field(const std::string& field_name, RegValue value) {
    auto field = find_field(field_name);
    if (!field) {
        throw std::runtime_error("Unknown register field: " + field_name);
    }
    if (field->read_only) {
        throw std::runtime_error("Field is read-only: " + field_name);
    }
    uint8_t width = field->bit_high - field->bit_low + 1;
    RegValue mask = (width >= 32) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    RegValue shifted = (value & mask) << field->bit_low;
    RegValue field_mask = mask << field->bit_low;
    read_modify_write(field_address(*field), field_mask, shifted);
}

}  // namespace bringup
