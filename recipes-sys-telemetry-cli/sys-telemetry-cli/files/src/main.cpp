#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    bool json = (argc > 1 && std::string(argv[1]) == "--json");
    double uptime = 0.0;
    std::ifstream("/proc/uptime") >> uptime;

    long total = 0, avail = 0, val = 0;
    std::string key, unit;
    std::ifstream mem("/proc/meminfo");
    while (mem >> key >> val >> unit) {
        if (key == "MemTotal:") total = val;
        else if (key == "MemAvailable:") avail = val;
    }

    if (json) {
        std::cout << "{\"uptime_sec\":" << uptime
                  << ",\"mem_total_kb\":" << total
                  << ",\"mem_available_kb\":" << avail << "}\n";
    } else {
        std::cout << "Uptime: " << uptime << "s | Available RAM: " << avail << " kB\n";
    }
    return 0;
}
