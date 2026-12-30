#ifndef CORSCONTROLLER_HPP
#define CORSCONTROLLER_HPP


#include "../util/Env.hpp"
#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/macro/component.hpp"
#include "oatpp/json/ObjectMapper.hpp"
#include <iterator>

#include OATPP_CODEGEN_BEGIN(ApiController) // <-- Begin codegen

class CorsController : public oatpp::web::server::api::ApiController
{
private:

public:
  CorsController(OATPP_COMPONENT(std::shared_ptr<ObjectMapper>, objectMapper))
      : oatpp::web::server::api::ApiController(objectMapper)
  {
  }

  // Tüm API path'leri için OPTIONS handler
  ENDPOINT("OPTIONS", "/api/*", handleOptions)
  {
    auto response = createResponse(Status::CODE_200, "");
    response->putHeader("Access-Control-Allow-Origin", corsOrigin());
    response->putHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    response->putHeader("Access-Control-Allow-Headers", "Content-Type, Authorization");
    response->putHeader("Access-Control-Max-Age", "86400");
    return response;
  }
};

#include OATPP_CODEGEN_END(ApiController) // <-- End codegen

#endif // 