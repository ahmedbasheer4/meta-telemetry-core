// gpio_button_input.cpp - Implementation of debounced edge-event input using libgpiod v2
#include "gpio_button_input.hpp"

#include <stdexcept>

namespace {
struct SettingsDeleter {
    void operator()(gpiod_line_settings* p) const noexcept {
        if (p) gpiod_line_settings_free(p);
    }
};

struct LineCfgDeleter {
    void operator()(gpiod_line_config* p) const noexcept {
        if (p) gpiod_line_config_free(p);
    }
};

struct ReqCfgDeleter {
    void operator()(gpiod_request_config* p) const noexcept {
        if (p) gpiod_request_config_free(p);
    }
};
} // namespace

GpioButtonInput::GpioButtonInput(const std::string& chip_path,
                                 unsigned int line_offset,
                                 const char* consumer,
                                 unsigned long debounce_us) {
    chip_.reset(gpiod_chip_open(chip_path.c_str()));
    if (!chip_) {
        throw std::runtime_error("Failed to open GPIO chip: " + chip_path);
    }

    std::unique_ptr<gpiod_line_settings, SettingsDeleter> settings(gpiod_line_settings_new());
    if (!settings) {
        throw std::runtime_error("Failed to allocate gpiod_line_settings");
    }

    gpiod_line_settings_set_direction(settings.get(), GPIOD_LINE_DIRECTION_INPUT);
    // Enable internal pull-up explicitly to prevent floating input on GPIO27.
    gpiod_line_settings_set_bias(settings.get(), GPIOD_LINE_BIAS_PULL_UP);
    // KY-004 push-button modules are active-low (falling edge on press).
    gpiod_line_settings_set_edge_detection(settings.get(), GPIOD_LINE_EDGE_FALLING);
    gpiod_line_settings_set_debounce_period_us(settings.get(), debounce_us);

    std::unique_ptr<gpiod_line_config, LineCfgDeleter> line_cfg(gpiod_line_config_new());
    if (!line_cfg) {
        throw std::runtime_error("Failed to allocate gpiod_line_config");
    }

    if (gpiod_line_config_add_line_settings(line_cfg.get(), &line_offset, 1, settings.get()) != 0) {
        throw std::runtime_error("Failed to add input line settings for GPIO" + std::to_string(line_offset));
    }

    std::unique_ptr<gpiod_request_config, ReqCfgDeleter> req_cfg(gpiod_request_config_new());
    if (!req_cfg) {
        throw std::runtime_error("Failed to allocate gpiod_request_config");
    }
    gpiod_request_config_set_consumer(req_cfg.get(), consumer);

    request_.reset(gpiod_chip_request_lines(chip_.get(), req_cfg.get(), line_cfg.get()));
    if (!request_) {
        throw std::runtime_error("Failed to request input line GPIO" + std::to_string(line_offset));
    }

    event_buf_.reset(gpiod_edge_event_buffer_new(4));
    if (!event_buf_) {
        throw std::runtime_error("Failed to allocate gpiod_edge_event_buffer");
    }
}

bool GpioButtonInput::wait_for_press(int64_t timeout_ms) {
    const int64_t timeout_ns = timeout_ms * 1000000LL;
    const int ret = gpiod_line_request_wait_edge_events(request_.get(), timeout_ns);
    if (ret <= 0) {
        return false; // Timeout (0) or interrupted/error (-1)
    }

    const int n = gpiod_line_request_read_edge_events(request_.get(), event_buf_.get(), 4);
    for (int i = 0; i < n; ++i) {
        gpiod_edge_event* ev = gpiod_edge_event_buffer_get_event(event_buf_.get(), i);
        if (ev && gpiod_edge_event_get_event_type(ev) == GPIOD_EDGE_EVENT_FALLING_EDGE) {
            return true;
        }
    }
    return false;
}