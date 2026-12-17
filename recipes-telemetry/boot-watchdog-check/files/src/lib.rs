pub const MAX_BOOT_TIME_MS: u32 = 5_000;
pub const TEMP_WARNING_C: f64 = 85.0;
pub const TEMP_CRITICAL_C: f64 = 105.0;

// Private internal helper (encapsulated inside lib.rs — no `pub`)
fn calculate_margin_ms(boot_ms: u32) -> i32 {
    (MAX_BOOT_TIME_MS as i32) - (boot_ms as i32)
}

pub fn evaluate_board_health(raw_boot_ms: u32, raw_temp_c: f64) -> i32 {
    // 1. Mutable setup -> freeze with shadowing so downstream logic can't mutate it
    let mut boot_ms = raw_boot_ms;
    if boot_ms == 0 {
        boot_ms = 1;
    }
    let boot_ms = boot_ms;

    let margin_ms = calculate_margin_ms(boot_ms);

    // 2. Expression-oriented if/else (idiomatic Rust, zero Clippy warnings)
    if margin_ms >= 0 && raw_temp_c < TEMP_WARNING_C {
        0 // OK
    } else if raw_temp_c >= TEMP_CRITICAL_C {
        3 // TEMP_CRITICAL
    } else if raw_temp_c >= TEMP_WARNING_C {
        2 // THERMAL_WARN
    } else {
        1 // SLOW_BOOT
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn nominal_boot_returns_zero() {
        assert_eq!(evaluate_board_health(3_200, 52.5), 0);
    }

    #[test]
    fn thermal_warning_overrides_fast_boot() {
        assert_eq!(evaluate_board_health(2_100, 88.0), 2);
    }

    #[test]
    fn thermal_critical_overrides_fast_boot() {
        assert_eq!(evaluate_board_health(2_100, 107.0), 3);
    }
}