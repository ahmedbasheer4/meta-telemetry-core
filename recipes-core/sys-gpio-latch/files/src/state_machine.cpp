// state_machine.cpp - Deterministic state transitions and output mapping
#include "state_machine.hpp"

namespace latch {

SystemState StateMachine::current_state() const noexcept {
    return state_;
}

SystemState StateMachine::on_button_press() noexcept {
    // Deterministic cycle: OFF -> READY -> DIAGNOSTIC -> FAULT -> OFF
    switch (state_) {
        case SystemState::OFF:
            state_ = SystemState::READY;
            break;
        case SystemState::READY:
            state_ = SystemState::DIAGNOSTIC;
            break;
        case SystemState::DIAGNOSTIC:
            state_ = SystemState::FAULT;
            break;
        case SystemState::FAULT:
            state_ = SystemState::OFF;
            break;
    }
    return state_;
}

void StateMachine::force_safe_state() noexcept {
    state_ = SystemState::OFF;
}

LedOutput StateMachine::current_outputs() const noexcept {
    switch (state_) {
        case SystemState::OFF:        return {false, false, false};
        case SystemState::READY:      return {true,  false, false}; // Green ON
        case SystemState::DIAGNOSTIC: return {false, false, true};  // Blue ON
        case SystemState::FAULT:      return {false, true,  false}; // Red ON
    }
    return {false, false, false};
}

} // namespace latch