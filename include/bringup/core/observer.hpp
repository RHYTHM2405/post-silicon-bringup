#pragma once

#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace bringup {

enum class InterruptSource { Gpio, PcieMsi, DdrAlert, Timer, Unknown };

struct InterruptEvent {
    InterruptSource source{InterruptSource::Unknown};
    uint32_t irq_number{0};
    uint32_t status_mask{0};
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void on_interrupt(const InterruptEvent& event) = 0;
    virtual void on_test_phase(const std::string& phase, bool started) = 0;
};

class Subject {
public:
    void attach(std::shared_ptr<IObserver> observer);
    void detach(const IObserver* observer);
    void notify_interrupt(const InterruptEvent& event);
    void notify_phase(const std::string& phase, bool started);

private:
    std::vector<std::weak_ptr<IObserver>> observers_;
    std::mutex mutex_;
};

class LoggingObserver : public IObserver {
public:
    void on_interrupt(const InterruptEvent& event) override;
    void on_test_phase(const std::string& phase, bool started) override;
};

}  // namespace bringup
