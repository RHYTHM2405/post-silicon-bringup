#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "bringup/core/observer.hpp"
#include "bringup/core/types.hpp"

namespace bringup {

using TestFn = std::function<TestResult()>;

class TestRunner {
public:
    explicit TestRunner(std::shared_ptr<Subject> subject = std::make_shared<Subject>());

    void add_test(const std::string& name, TestFn fn);
    void attach_observer(std::shared_ptr<IObserver> observer);
    std::vector<TestResult> run_all();
    std::vector<TestResult> run_interrupt_driven(uint32_t timeout_ms);

    const std::vector<TestResult>& last_results() const { return results_; }

private:
    std::shared_ptr<Subject> subject_;
    std::vector<std::pair<std::string, TestFn>> tests_;
    std::vector<TestResult> results_;
    bool irq_received_{false};
};

}  // namespace bringup
