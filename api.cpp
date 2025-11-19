#include <iostream>
#include <thread>
#include <chrono>
#include <sys/types.h>
#include <sys/sysctl.h>
#include "httplib.h"  // Make sure this file is in the same folder

// Function to get CPU brand string
std::string getCPUBrand() {
    char buffer[128];
    size_t bufferlen = sizeof(buffer);
    sysctlbyname("machdep.cpu.brand_string", &buffer, &bufferlen, NULL, 
0);
    return std::string(buffer);
}

// Function to get number of CPU cores
int getCPUCores() {
    int cores;
    size_t size = sizeof(cores);
    sysctlbyname("hw.ncpu", &cores, &size, NULL, 0);
    return cores;
}

// Fake CPU usage (placeholder, macOS requires more code for real usage)
double getCPUUsage() {
    return 20.0 + (rand() % 30);  // returns random 20-50%
}

int main() {
    httplib::Server svr;

    svr.Get("/cpu", [](const httplib::Request&, httplib::Response& res) {
        std::string cpuBrand = getCPUBrand();
        int cores = getCPUCores();
        double usage = getCPUUsage();

        std::string json = "{";
        json += "\"cpu_brand\": \"" + cpuBrand + "\",";
        json += "\"cores\": " + std::to_string(cores) + ",";
        json += "\"usage_percent\": " + std::to_string(usage);
        json += "}";

        res.set_content(json, "application/json");
    });

    std::cout << "API running on http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);

    return 0;
}

