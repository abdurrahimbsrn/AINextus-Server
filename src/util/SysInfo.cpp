#include "SysInfo.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <chrono>
#include <thread>
#include <sys/statvfs.h>
#include "../storage/ModelStore.hpp"


double SysInfo::getRamUsage()
{
    std::ifstream meminfo("/proc/meminfo");
    std::string line;
    double total = 0, free = 0, available = 0;

    while (std::getline(meminfo, line))
    {
        if (line.find("MemTotal:") == 0)
            std::istringstream(line.substr(9)) >> total;
        else if (line.find("MemAvailable:") == 0)
            std::istringstream(line.substr(13)) >> available;

        if (total > 0 && available > 0)
            break;
    }

    if (total == 0)
        return 0.0;
    return ((total - available) / total) * 100.0;
}

double SysInfo::getCpuUsage()
{
    // CPU usage hesaplamak için kısa süreli /proc/stat okumaları arasında fark alınır
    std::ifstream stat("/proc/stat");
    std::string line;
    std::getline(stat, line);
    std::istringstream ss1(line);
    std::string cpu;
    unsigned long long user1, nice1, system1, idle1;
    ss1 >> cpu >> user1 >> nice1 >> system1 >> idle1;

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    stat.clear();
    stat.seekg(0, std::ios::beg);
    std::getline(stat, line);
    std::istringstream ss2(line);
    unsigned long long user2, nice2, system2, idle2;
    ss2 >> cpu >> user2 >> nice2 >> system2 >> idle2;

    unsigned long long total1 = user1 + nice1 + system1 + idle1;
    unsigned long long total2 = user2 + nice2 + system2 + idle2;

    unsigned long long totalDiff = total2 - total1;
    unsigned long long idleDiff = idle2 - idle1;

    if (totalDiff == 0)
        return 0.0;
    return (100.0 * (totalDiff - idleDiff)) / totalDiff;
}

// double SysInfo::getDiskUsage() {
//     struct statvfs stat;
//     if (statvfs("/", &stat) != 0) return 0.0;
//
//     unsigned long long total = stat.f_blocks * stat.f_frsize;
//     unsigned long long free = stat.f_bfree * stat.f_frsize;
//     return (double)(total - free) / total * 100.0;
// }


u_int64_t SysInfo::getDiskUsage()
{

    u_int64_t totalUsageDisk = 0;
    auto models = ModelStore::getInstance().getDownloadedModels();
    if (!models)
    {
        return 0;
    }
    for (auto model : *models)
    {
        totalUsageDisk += model->size;
    }
    return totalUsageDisk;
}
int SysInfo::getNumberOfRunningModels()
{
    auto models = ModelStore::getInstance().getRunningModels();
    if (!models)
    {
        return 0;
    }
    return models->size();
}
int SysInfo::getNumberOfTotalReq()
{
    return ModelStore::getInstance().getTotalReq();
}
