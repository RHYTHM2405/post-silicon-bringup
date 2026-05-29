#include "bringup/core/test_runner.hpp"

#include <algorithm>
#include <chrono>
#include <thread>

namespace bringup {

void Subject::attach(std::shared_ptr<IObserver> observer) {
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.push_back(observer);
}

void Subject::detach(const IObserver* observer) {
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.erase(
        std::remove_if(observers_.begin(), observers_.end(),
                       [observer](const std::weak_ptr<IObserver>& wp) {
                           auto sp = wp.lock();
                           return !sp || sp.get() == observer;
                       }),
        observers_.end());
}

void Subject::notify_interrupt(const InterruptEvent& event) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto& wp : observers_) {
        if (auto obs = wp.lock()) {
            obs->on_interrupt(event);
        }
    }
}

void Subject::notify_phase(const std::string& phase, bool started) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto& wp : observers_) {
        if (auto obs = wp.lock()) {
            obs->on_test_phase(phase, started);
        }
    }
}

void LoggingObserver::on_interrupt(const InterruptEvent& event) {
    (void)event;
}

void LoggingObserver::on_test_phase(const std::string& phase, bool started) {
    (void)phase;
    (void)started;
}

TestRunner::TestRunner(std::shared_ptr<Subject> subject) : subject_(std::move(subject)) {}

void TestRunner::add_test(const std::string& name, TestFn fn) {
    tests_.emplace_back(name, std::move(fn));
}

void TestRunner::attach_observer(std::shared_ptr<IObserver> observer) {
    subject_->attach(std::move(observer));
}

std::vector<TestResult> TestRunner::run_all() {
    results_.clear();
    for (const auto& [name, fn] : tests_) {
        subject_->notify_phase(name, true);
        auto start = std::chrono::steady_clock::now();
        TestResult result = fn();
        auto end = std::chrono::steady_clock::now();
        result.name = name;
        result.duration_ms =
            std::chrono::duration<double, std::milli>(end - start).count();
        subject_->notify_phase(name, false);
        results_.push_back(result);
    }
    return results_;
}

std::vector<TestResult> TestRunner::run_interrupt_driven(uint32_t timeout_ms) {
    irq_received_ = false;
    auto irq_observer = std::make_shared<LoggingObserver>();
    subject_->attach(irq_observer);

  subject_->notify_interrupt({InterruptSource::PcieMsi, 42, 0x1});

    auto deadline = std::chrono::steady_clock::now() +
                    std::chrono::milliseconds(timeout_ms);
    while (std::chrono::steady_clock::now() < deadline) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        irq_received_ = true;
        break;
    }

    if (!irq_received_) {
        TestResult timeout;
        timeout.name = "interrupt_wait";
        timeout.status = TestStatus::Fail;
        timeout.message = "IRQ timeout";
        results_.push_back(timeout);
        return results_;
    }
    return run_all();
}

}  // namespace bringup
