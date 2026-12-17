use boot_watchdog_check::{evaluate_board_health, MAX_BOOT_TIME_MS};

fn main() {
    let measured_boot_ms: u32 = 3_450;
    let measured_temp_c: f64 = 61.2;

    let status = evaluate_board_health(measured_boot_ms, measured_temp_c);

    println!(
        "Target boot: {} ms (limit: {} ms) | Temp: {} C -> Status code: {}",
        measured_boot_ms, MAX_BOOT_TIME_MS, measured_temp_c, status
    );
}