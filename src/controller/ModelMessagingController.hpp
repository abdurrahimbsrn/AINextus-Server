#ifndef MODELMESSAGINGCONTROLLER_HPP
#define MODELMESSAGINGCONTROLLER_HPP


#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/json/ObjectMapper.hpp"
#include "../service//ModelMessagingService.hpp"


#include OATPP_CODEGEN_BEGIN(ApiController) // <-- Begin codegen

class ModelMessagingController : public oatpp::web::server::api::ApiController
{
private:
  std::shared_ptr<ModelMessagingService> m_modelMessagingService;
public:
  ModelMessagingController(OATPP_COMPONENT(std::shared_ptr<ObjectMapper>, objectMapper),
                  OATPP_COMPONENT(std::shared_ptr<ModelMessagingService>, modelMessagingService)
                )
      : oatpp::web::server::api::ApiController(objectMapper), m_modelMessagingService(modelMessagingService)
  {
  }

  ENDPOINT("POST", "/ainextus/{modelContainer}", sendMessage,
           PATH(String, modelContainer),
           BODY_STRING(String, message))
  {
    OATPP_LOGi("ModelMessagingController", ("Model adı: " + std::string(modelContainer)).c_str());
    m_modelMessagingService->sendDataToModel(modelContainer, message);
    OATPP_LOGi("ModelMessagingController", ("Veri gönderildi: " + std::string(message)).c_str());
    auto reply = m_modelMessagingService->getResponseFromModel(modelContainer);
    
    OATPP_LOGi("ModelMessagingController", ("Modelden cevap: " + std::string(reply)).c_str());

    return createResponse(Status::CODE_200, reply);
  }
  
};
#include OATPP_CODEGEN_END(ApiController) // <-- End codegen

#endif // MODELMESSAGINGCONTROLLER_HPP
