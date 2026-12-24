// main.cpp - Event-driven RGB controller using GpioLineGuard (RAII + Custom Deleters)
#include <atomic>
#include <csignal>
#include <iostream>

#include "gpio_button_input.hpp"
#include "gpio_latch_guard.hpp"
#include "state_machine.hpp"

namespace {
constexpr const char* kChipPath = "/dev/gpiochip0";

// BCM pin assignments
constexpr unsigned int kPinGreen  = 17; // Physical Pin 11
constexpr unsigned int kPinRed    = 22; // Physical Pin 15
constexpr unsigned int kPinBlue   = 23; // Physical Pin 16
constexpr unsigned int kPinButton = 27; // Physical Pin 13

std::atomic<bool> g_running{true};

void handle_signal(int /*signum*/) {
    g_running.store(false, std::memory_order_relaxed);
}

void apply_outputs(const latch::LedOutput& out,
                   GpioLineGuard& green,
                   GpioLineGuard& red,
                   GpioLineGuard& blue) {
    // Clear all channels first to prevent brief multi-color overlap
    green.set_low();
    red.set_low();
    blue.set_low();

    if (out.green) green.set_high();
    if (out.red)   red.set_high();
    if (out.blue)  blue.set_high();
}
} // namespace

int main() {
    std::signal(SIGTERM, handle_signal);
    std::signal(SIGINT, handle_signal);

    try {
        // Exclusive RAII ownership for each RGB channel (custom deleters + latch-safe teardown)
        GpioLineGuard led_green(kChipPath, kPinGreen, "sys-gpio-latch-g");
        GpioLineGuard led_red(kChipPath, kPinRed, "sys-gpio-latch-r");
        GpioLineGuard led_blue(kChipPath, kPinBlue, "sys-gpio-latch-b");

        GpioButtonInput button(kChipPath, kPinButton, "sys-gpio-latch-btn", 50000);

        latch::StateMachine sm;
        apply_outputs(sm.current_outputs(), led_green, led_red, led_blue);

        std::cout << "sys-gpio-latch started | state="
                  << latch::StateMachine::to_string(sm.current_state()) << std::endl;

        while (g_running.load(std::memory_order_relaxed)) {
            if (button.wait_for_press(200)) {
                const auto next = sm.on_button_press();
                apply_outputs(sm.current_outputs(), led_green, led_red, led_blue);
                std::cout << "Button press -> state="
                          << latch::StateMachine::to_string(next) << std::endl;
            }
        }

        // GpioLineGuard destructors automatically drive G, R, B LOW on scope exit
        sm.force_safe_state();
        std::cout << "sys-gpio-latch finished cleanly" << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}