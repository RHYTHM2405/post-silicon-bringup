#include "bringup/subsystems/memory_verifier.hpp"

namespace bringup {

MemoryVerifier::MemoryVerifier(MemReadFn read, MemWriteFn write, uint64_t base, uint64_t size)
    : read_(std::move(read)), write_(std::move(write)), base_(base), size_(size) {}

TestResult MemoryVerifier::march_c_minus() {
    TestResult r;
    r.name = "march_c_minus";
    const uint32_t pattern = 0xAAAAAAAAu;
    for (uint64_t off = 0; off < size_; off += 4) {
        write_(base_ + off, pattern);
    }
    for (uint64_t off = 0; off < size_; off += 4) {
        if (read_(base_ + off) != pattern) {
            r.status = TestStatus::Fail;
            r.message = "March C- read mismatch";
            return r;
        }
    }
    r.status = TestStatus::Pass;
    return r;
}

TestResult MemoryVerifier::checkerboard() {
    TestResult r;
    r.name = "checkerboard";
    for (uint64_t off = 0; off < size_; off += 4) {
        uint32_t val = ((off / 4) % 2) ? 0x55555555u : 0xAAAAAAAAu;
        write_(base_ + off, val);
    }
    for (uint64_t off = 0; off < size_; off += 4) {
        uint32_t expected = ((off / 4) % 2) ? 0x55555555u : 0xAAAAAAAAu;
        if (read_(base_ + off) != expected) {
            r.status = TestStatus::Fail;
            r.message = "Checkerboard mismatch";
            return r;
        }
    }
    r.status = TestStatus::Pass;
    return r;
}

TestResult MemoryVerifier::address_walk() {
    TestResult r;
    r.name = "address_walk";
    for (uint64_t off = 0; off < size_; off += 4) {
        write_(base_ + off, static_cast<uint32_t>(off));
    }
    for (uint64_t off = 0; off < size_; off += 4) {
        if (read_(base_ + off) != static_cast<uint32_t>(off)) {
            r.status = TestStatus::Fail;
            r.message = "Address walk failed";
            return r;
        }
    }
    r.status = TestStatus::Pass;
    return r;
}

}  // namespace bringup
