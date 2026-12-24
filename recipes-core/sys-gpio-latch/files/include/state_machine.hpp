// state_machine.hpp - Pure C++ state machine (hardware-agnostic, unit-testable)
#pragma once

#include <string_view>

namespace latch {

// Operational states mapped to RGB status LED channels.
enum class SystemState {
    OFF,         // Safe state: all LEDs LOW
    READY,       // Green LED (GPIO17): system healthy
    DIAGNOSTIC,  // Blue LED (GPIO23): diagnostic / busy
    FAULT        // Red LED (GPIO22): fault / latch active
};

// Logical RGB output state decoupled from physical BCM pin numbers.
struct LedOutput {
    bool green = false;
    bool red   = false;
    bool blue  = false;

    constexpr bool operator==(const LedOutput& other) const noexcept {
        return green == other.green && red == other.red && blue == other.blue;
    }
};

class StateMachine {
public:
    StateMachine() = default;

    // Returns the current operational state.
    SystemState current_state() const noexcept;

    // Advances the state machine on a button press event.
    SystemState on_button_press() noexcept;

    // Forces immediate transition into the safe OFF state.
    void force_safe_state() noexcept;

    // Maps the current state to logical RGB outputs.
    LedOutput current_outputs() const noexcept;

    // Human-readable name for logging.
    static constexpr std::string_view to_string(SystemState state) noexcept {
        switch (state) {
            case SystemState::OFF:        return "OFF";
            case SystemState::READY:      return "READY (GREEN)";
            case SystemState::DIAGNOSTIC: return "DIAGNOSTIC (BLUE)";
            case SystemState::FAULT:      return "FAULT (RED)";
        }
        return "UNKNOWN";
    }

private:
    SystemState state_ = SystemState::OFF;
};

} // namespace latch