// gpio_latch_guard.cpp - Exception-safe libgpiod v2 implementation
#include "gpio_latch_guard.hpp"
#include <cerrno>
#include <cstring>
#include <memory>
#include <stdexcept>

namespace {
// Anonymous namespace keeps temporary config deleters internal to this TU.
struct LineSettingsDeleter {
    void operator()(gpiod_line_settings* p) const noexcept {
        if (p) gpiod_line_settings_free(p);
    }
};

struct LineConfigDeleter {
    void operator()(gpiod_line_config* p) const noexcept {
        if (p) gpiod_line_config_free(p);
    }
};

struct RequestConfigDeleter {
    void operator()(gpiod_request_config* p) const noexcept {
        if (p) gpiod_request_config_free(p);
    }
};

using LineSettingsPtr  = std::unique_ptr<gpiod_line_settings, LineSettingsDeleter>;
using LineConfigPtr    = std::unique_ptr<gpiod_line_config, LineConfigDeleter>;
using RequestConfigPtr = std::unique_ptr<gpiod_request_config, RequestConfigDeleter>;
} // namespace

GpioLineGuard::GpioLineGuard(const std::string& chip_path,
                             unsigned int line_offset,
                             const char* consumer)
    : chip_(nullptr), request_(nullptr), line_offset_(line_offset) {
    // 1. Open GPIO character device (e.g., /dev/gpiochip0).
    chip_.reset(gpiod_chip_open(chip_path.c_str()));
    if (!chip_) {
        throw std::runtime_error("gpiod_chip_open failed: " + std::string(std::strerror(errno)));
    }

    // 2. Allocate temporary libgpiod v2 configuration structs (auto-freed on scope exit).
    LineSettingsPtr settings(gpiod_line_settings_new());
    LineConfigPtr line_cfg(gpiod_line_config_new());
    RequestConfigPtr req_cfg(gpiod_request_config_new());

    if (!settings || !line_cfg || !req_cfg) {
        throw std::runtime_error("Failed to allocate libgpiod config structs");
    }

    // 3. Configure direction = OUTPUT with safe initial value = INACTIVE (0).
    gpiod_line_settings_set_direction(settings.get(), GPIOD_LINE_DIRECTION_OUTPUT);
    gpiod_line_settings_set_output_value(settings.get(), GPIOD_LINE_VALUE_INACTIVE);

    if (gpiod_line_config_add_line_settings(line_cfg.get(), &line_offset_, 1, settings.get()) < 0) {
        throw std::runtime_error("gpiod_line_config_add_line_settings failed");
    }

    // 4. Tag ownership with consumer name and request the line.
    gpiod_request_config_set_consumer(req_cfg.get(), consumer);
    request_.reset(gpiod_chip_request_lines(chip_.get(), req_cfg.get(), line_cfg.get()));
    if (!request_) {
        throw std::runtime_error("gpiod_chip_request_lines failed");
    }
}

void GpioLineGuard::set_high() {
    set_value(GPIOD_LINE_VALUE_ACTIVE);
}

void GpioLineGuard::set_low() {
    set_value(GPIOD_LINE_VALUE_INACTIVE);
}

void GpioLineGuard::set_value(gpiod_line_value val) {
    if (!request_) {
        throw std::runtime_error("GPIO line request is not initialized");
    }
    if (gpiod_line_request_set_value(request_.get(), line_offset_, val) < 0) {
        throw std::runtime_error("gpiod_line_request_set_value failed: " + std::string(std::strerror(errno)));
    }
}

GpioLineGuard::~GpioLineGuard() noexcept {
    // Call libgpiod directly (never a throwing helper) inside a noexcept destructor.
    if (request_) {
        gpiod_line_request_set_value(request_.get(), line_offset_, GPIOD_LINE_VALUE_INACTIVE);
    }
}