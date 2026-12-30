#ifndef SYSTEMCONTROLLER_HPP
#define SYSTEMCONTROLLER_HPP

#include "../service/SystemService.hpp"
#include "../service/operations/scanner/ModelScanner.hpp"
#include "oatpp/web/server/api/ApiController.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController) // <-- Begin codegen

class SystemController : public oatpp::web::server::api::ApiController
{
private:
    std::shared_ptr<SystemService> m_systemService;

public:
    SystemController(
        OATPP_COMPONENT(std::shared_ptr<SystemService>, systemService),
        OATPP_COMPONENT(std::shared_ptr<oatpp::web::server::api::ApiController::ObjectMapper>, objectMapper))
        : oatpp::web::server::api::ApiController(objectMapper), m_systemService(systemService)
    {
    }

    ENDPOINT("POST", "/system/shutDown", shutDown)
    {
        OATPP_LOGi("SystemController", "Kapatma isteği geldi");
        m_systemService->shutdownSystem();
        return createResponse(Status::CODE_200, "true");
    }

    ENDPOINT("POST", "/system/scan", scanModels)
    {
        OATPP_LOGi("SystemController", "Tarama isteği geldi");
        ModelScanner::scanDownloadedModels();
        ModelScanner::scanRunningModels();
        return createResponse(Status::CODE_200, "true");
    }
    ENDPOINT("GET", "/system/getStatus", getStatus)
    {
        OATPP_LOGi("SystemController", "Sistem durumu gönderiliyor");
        auto statusDto = m_systemService->getSystemStatus();
        return createDtoResponse(Status::CODE_200, statusDto);
    }
};
#include OATPP_CODEGEN_END(ApiController) // <-- End codegen

#endif // SYSTEMCONTROLLER_HPP
