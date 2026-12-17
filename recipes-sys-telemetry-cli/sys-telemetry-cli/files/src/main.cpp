#include <chrono>
#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>

namespace {
volatile std::sig_atomic_t g_keep_running = 1;

void handle_signal(int /*signum*/) {
    g_keep_running = 0;
}

void emit_sample(bool json_mode) {
    double uptime = 0.0;
    std::ifstream("/proc/uptime") >> uptime;

    long total = 0;
    long avail = 0;
    long val = 0;
    std::string key;
    std::string unit;
    std::ifstream mem("/proc/meminfo");
    while (mem >> key >> val >> unit) {
        if (key == "MemTotal:") {
            total = val;
        } else if (key == "MemAvailable:") {
            avail = val;
        }
    }

    // Use std::endl to force stream flush when stdout is piped to systemd-journald
    if (json_mode) {
        std::cout << "{\"uptime_sec\":" << uptime
                  << ",\"mem_total_kb\":" << total
                  << ",\"mem_available_kb\":" << avail << "}"
                  << std::endl;
    } else {
        std::cout << "Uptime: " << uptime << "s | Available RAM: " << avail << " kB"
                  << std::endl;
    }
}
} // namespace

int main(int argc, char* argv[]) {
    bool json_mode = false;
    int interval_sec = 0;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--json") {
            json_mode = true;
        } else if (arg == "--interval" && (i + 1) < argc) {
            interval_sec = std::atoi(argv[++i]);
        }
    }

    // Preserve backward-compatible single-shot CLI behavior when --interval is not set
    if (interval_sec <= 0) {
        emit_sample(json_mode);
        return 0;
    }

    // Register POSIX signal handlers for clean systemd stop/restart
    std::signal(SIGTERM, handle_signal);
    std::signal(SIGINT, handle_signal);

    while (g_keep_running != 0) {
        emit_sample(json_mode);

        // Sleep in 1-second slices so SIGTERM exits promptly within ~1s
        for (int s = 0; s < interval_sec && g_keep_running != 0; ++s) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }

    std::cout << "{\"event\":\"sys_telemetry_stopped\"}" << std::endl;
    return 0;
}
