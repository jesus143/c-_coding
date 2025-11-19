#include <iostream>
#include <thread>
#include <chrono>
#include <sys/sysctl.h>
#include <mach/mach.h>

double getCPUUsage() {
    host_cpu_load_info_data_t cpuinfo;
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;
    if (host_statistics(mach_host_self(), HOST_CPU_LOAD_INFO, 
(host_info_t)&cpuinfo, &count) != KERN_SUCCESS) {
        return -1.0;
    }
    static uint64_t prev_total = 0, prev_idle = 0;
    uint64_t user = cpuinfo.cpu_ticks[CPU_STATE_USER];
    uint64_t system = cpuinfo.cpu_ticks[CPU_STATE_SYSTEM];
    uint64_t idle = cpuinfo.cpu_ticks[CPU_STATE_IDLE];
    uint64_t nice = cpuinfo.cpu_ticks[CPU_STATE_NICE];

    uint64_t total = user + system + idle + nice;
    double cpu = 0.0;
    if (prev_total != 0) {
        cpu = (double)((total - prev_total) - (idle - prev_idle)) / (total 
- prev_total) * 100.0;
    }
    prev_total = total;
    prev_idle = idle;
    return cpu;
}

void getMemoryUsage() {
    mach_msg_type_number_t count = HOST_VM_INFO_COUNT;
    vm_statistics_data_t vmstat;
    if (host_statistics(mach_host_self(), HOST_VM_INFO, 
(host_info_t)&vmstat, &count) != KERN_SUCCESS) {
        std::cout << "Failed to get memory info\n";
        return;
    }
    int64_t page_size;
    size_t size = sizeof(page_size);
    sysctlbyname("hw.pagesize", &page_size, &size, NULL, 0);

    int64_t free_mem = vmstat.free_count * page_size / (1024 * 1024);
    int64_t used_mem = (vmstat.active_count + vmstat.inactive_count + 
vmstat.wire_count) * page_size / (1024 * 1024);

    std::cout << "Memory Used: " << used_mem << " MB, Free: " << free_mem 
<< " MB\n";
}

int main() {
    while (true) {
        double cpu = getCPUUsage();
        if (cpu >= 0)
            std::cout << "CPU Usage: " << cpu << "%\n";
        getMemoryUsage();
        std::cout << "--------------------------\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    return 0;
}

