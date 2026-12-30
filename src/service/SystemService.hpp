#ifndef SYSTEMSERVICE_HPP
#define SYSTEMSERVICE_HPP

#include "oatpp/base/Log.hpp"
#include <iostream>
#include <csignal>
#include "operations/scanner/ModelScanner.hpp"
#include "../client/DockerModelManager.hpp"
#include "../storage/ModelRepository.hpp"
#include "../storage/ModelStore.hpp"
#include "../util/SysInfo.hpp"
#include "../dto/SystemStatusDto.hpp"


class SystemService
{
public:
    SystemService();
    void shutdownSystem();
    oatpp::Object<SystemStatusDto> getSystemStatus();
private:
    bool saveModels();
    std::shared_ptr<ModelRepository> m_modelRepository;
    std::chrono::system_clock::time_point startTime;

};

#endif // SYSTEMSERVICE_HPP