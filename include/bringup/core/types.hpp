#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace bringup {

using RegAddr = uint32_t;
using RegValue = uint32_t;

enum class TestStatus { Pass, Fail, Skip, Error };

struct TestResult {
    std::string name;
    TestStatus status{TestStatus::Skip};
    std::string message;
    double duration_ms{0.0};
};

struct TimingViolation {
    std::string subsystem;
    std::string signal;
    double measured_ns{0.0};
    double limit_ns{0.0};
};

}  // namespace bringup
