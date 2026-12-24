// gpio_latch_guard.hpp - RAII & Facade wrapper for libgpiod v2 line ownership
#pragma once

#include <gpiod.h>
#include <memory>
#include <string>

class GpioLineGuard {
public:
    // Acquire exclusive ownership of a GPIO output line, initialized safely to INACTIVE (0).
    // Marked explicit to prevent accidental copy-list-initialization.
    explicit GpioLineGuard(const std::string& chip_path,
                           unsigned int line_offset,
                           const char* consumer);

    // Non-copyable to guarantee single ownership of the physical hardware line.
    GpioLineGuard(const GpioLineGuard&) = delete;
    GpioLineGuard& operator=(const GpioLineGuard&) = delete;

    // Public facade API to drive the GPIO line without exposing libgpiod C types.
    void set_high();
    void set_low();

    // noexcept destructor: explicitly drives the line INACTIVE (0) to defeat the
    // BCM2711 output latch trap before automatic handle release.
    ~GpioLineGuard() noexcept;

private:
    // Stateless functor deleters (0-byte overhead via Empty Base Optimization).
    struct ChipDeleter {
        void operator()(gpiod_chip* p) const noexcept {
            if (p) gpiod_chip_close(p);
        }
    };

    struct RequestDeleter {
        void operator()(gpiod_line_request* p) const noexcept {
            if (p) gpiod_line_request_release(p);
        }
    };

    using ChipPtr    = std::unique_ptr<gpiod_chip, ChipDeleter>;
    using RequestPtr = std::unique_ptr<gpiod_line_request, RequestDeleter>;

    void set_value(gpiod_line_value val);

    // Declaration order matters! Destruction runs in reverse order:
    // request_ is released BEFORE chip_ is closed.
    ChipPtr chip_{nullptr};
    RequestPtr request_{nullptr};
    unsigned int line_offset_{0};
};