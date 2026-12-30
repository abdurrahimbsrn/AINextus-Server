#pragma once

#include <string>

class SysInfo {
public:
    static double getRamUsage();          // Yüzde olarak RAM kullanımını döner
    static double getCpuUsage();          // Yüzde olarak CPU kullanımını döner
    static u_int64_t getDiskUsage();         // Yüzde olarak disk kullanımını döner
    static int getNumberOfTotalReq(); 
    static std::string getUptime();       // Sistem ne kadar süredir açık
    static int getNumberOfRunningModels();
};
