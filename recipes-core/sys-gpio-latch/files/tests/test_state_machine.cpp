// test_state_machine.cpp - Host-side unit tests for latch::StateMachine
#include <cassert>
#include <iostream>

#include "state_machine.hpp"

int main() {
    using latch::LedOutput;
    using latch::StateMachine;
    using latch::SystemState;

    StateMachine sm;

    // 1. Initial state must be safe (OFF)
    assert(sm.current_state() == SystemState::OFF);
    assert(sm.current_outputs() == (LedOutput{false, false, false}));

    // 2. Full button-press cycle: OFF -> READY -> DIAGNOSTIC -> FAULT -> OFF
    assert(sm.on_button_press() == SystemState::READY);
    assert(sm.current_outputs() == (LedOutput{true, false, false}));

    assert(sm.on_button_press() == SystemState::DIAGNOSTIC);
    assert(sm.current_outputs() == (LedOutput{false, false, true}));

    assert(sm.on_button_press() == SystemState::FAULT);
    assert(sm.current_outputs() == (LedOutput{false, true, false}));

    assert(sm.on_button_press() == SystemState::OFF);
    assert(sm.current_outputs() == (LedOutput{false, false, false}));

    // 3. Force safe state from an active state
    assert(sm.on_button_press() == SystemState::READY);
    sm.force_safe_state();
    assert(sm.current_state() == SystemState::OFF);
    assert(sm.current_outputs() == (LedOutput{false, false, false}));

    std::cout << "[PASS] All StateMachine unit tests succeeded." << std::endl;
    return 0;
}