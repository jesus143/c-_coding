#include <iostream>
#include <sys/sysctl.h>
#include <unistd.h>

int main() {
    // Get CPU type
    char cpuType[128];
    size_t size = sizeof(cpuType);
    if (sysctlbyname("machdep.cpu.brand_string", &cpuType, &size, nullptr, 
0) == 0) {
        std::cout << "CPU: " << cpuType << std::endl;
    } else {
        std::cout << "Could not get CPU info" << std::endl;
    }

    // Get number of cores
    int cores;
    size = sizeof(cores);
    if (sysctlbyname("hw.ncpu", &cores, &size, nullptr, 0) == 0) {
        std::cout << "Number of cores: " << cores << std::endl;
    } else {
        std::cout << "Could not get core count" << std::endl;
    }

    // Get macOS version
    char osVersion[128];
    size = sizeof(osVersion);
    if (sysctlbyname("kern.osproductversion", &osVersion, &size, nullptr, 
0) == 0) {
        std::cout << "macOS Version: " << osVersion << std::endl;
    } else {
        std::cout << "Could not get macOS version" << std::endl;
    }

    return 0;
}

