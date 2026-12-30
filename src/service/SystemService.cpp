#include "SystemService.hpp"
SystemService::SystemService()
{
    m_modelRepository = std::make_shared<ModelRepository>();
    startTime = std::chrono::system_clock::now();
    // m_modelRepository->loadModelsFromJson();          // Uygulama başladığında modelleri yükle
}

void SystemService::shutdownSystem()
{
    OATPP_LOGi("Service", "Kapatma isteği işleniyor.");

    if (saveModels())
    {
        OATPP_LOGi("SystemService", "Modeller JSON dosyasına kaydedildi.");
    }
    else
    {
        OATPP_LOGe("SystemService", "Modeller JSON dosyasına kaydedilemedi!");
    }

    raise(SIGINT); // Ana process’e sinyal gönder
}
bool SystemService::saveModels()
{
    bool stopAllModelsCntrl = DockerModelManager::stopAllModels();
    if (stopAllModelsCntrl)
    {
        OATPP_LOGi("SystemService", "Modeller durduruldu. Sistem kapanmaya hazır.");
        ModelScanner::scanRunningModels();

        auto models = ModelStore::getInstance().getDownloadedModels();
        return m_modelRepository->saveModelsToJson(models);
    }
    return false;
}
oatpp::Object<SystemStatusDto> SystemService::getSystemStatus()
{
    auto dto = SystemStatusDto::createShared();

    // Sistem bilgilerini çek
    dto->cpuUsage = SysInfo::getCpuUsage();
    dto->ramUsage = SysInfo::getRamUsage();
    dto->diskUsage = SysInfo::getDiskUsage();
    dto->runningModels = SysInfo::getNumberOfRunningModels();
    dto->totalRequests = SysInfo::getNumberOfTotalReq();

    // Uptime hesabı
    auto now = std::chrono::system_clock::now();
    auto uptimeDuration = std::chrono::duration_cast<std::chrono::seconds>(now - startTime);

    auto seconds = uptimeDuration.count();
    auto hours = seconds / 3600;
    auto minutes = (seconds % 3600) / 60;
    auto secs = seconds % 60;

    char buf[32];
    std::snprintf(buf, sizeof(buf), "%02lld:%02lld:%02lld",
                  static_cast<long long>(hours),
                  static_cast<long long>(minutes),
                  static_cast<long long>(secs));

    dto->upTime = oatpp::String(buf);

    return dto;
}
