// gpio_button_input.hpp - RAII wrapper for libgpiod v2 debounced button input (C API)
#pragma once

#include <gpiod.h>
#include <memory>
#include <string>

class GpioButtonInput {
public:
    // Acquire exclusive ownership of an input line configured for falling-edge
    // events with kernel-level debounce.
    explicit GpioButtonInput(const std::string& chip_path,
                             unsigned int line_offset,
                             const char* consumer,
                             unsigned long debounce_us = 50000);

    // Non-copyable to guarantee single ownership of the physical hardware line.
    GpioButtonInput(const GpioButtonInput&) = delete;
    GpioButtonInput& operator=(const GpioButtonInput&) = delete;

    // Blocks up to timeout_ms waiting for a falling-edge button press.
    // Returns true if a press event was received, false on timeout or error.
    bool wait_for_press(int64_t timeout_ms);

    ~GpioButtonInput() noexcept = default;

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

    struct BufferDeleter {
        void operator()(gpiod_edge_event_buffer* p) const noexcept {
            if (p) gpiod_edge_event_buffer_free(p);
        }
    };

    using ChipPtr    = std::unique_ptr<gpiod_chip, ChipDeleter>;
    using RequestPtr = std::unique_ptr<gpiod_line_request, RequestDeleter>;
    using BufferPtr  = std::unique_ptr<gpiod_edge_event_buffer, BufferDeleter>;

    // Declaration order guarantees reverse teardown: buffer_ -> request_ -> chip_.
    ChipPtr chip_{nullptr};
    RequestPtr request_{nullptr};
    BufferPtr event_buf_{nullptr};
};