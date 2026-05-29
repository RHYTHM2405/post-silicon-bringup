#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "bringup/core/types.hpp"

namespace bringup {

using MemReadFn = std::function<uint32_t(uint64_t addr)>;
using MemWriteFn = std::function<void(uint64_t addr, uint32_t value)>;

class MemoryVerifier {
public:
    MemoryVerifier(MemReadFn read, MemWriteFn write, uint64_t base, uint64_t size);

    TestResult march_c_minus();
    TestResult checkerboard();
    TestResult address_walk();

private:
    MemReadFn read_;
    MemWriteFn write_;
    uint64_t base_;
    uint64_t size_;
};

}  // namespace bringup
