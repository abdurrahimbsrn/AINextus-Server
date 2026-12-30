#ifndef AppComponent_hpp
#define AppComponent_hpp

#include "oatpp/web/server/HttpConnectionHandler.hpp"
#include "oatpp/network/tcp/server/ConnectionProvider.hpp"
#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/json/ObjectMapper.hpp"
#include "oatpp/macro/component.hpp"
#include "oatpp/web/server/interceptor/AllowCorsGlobal.hpp"
#include "service/ModelService.hpp"

class AppComponent
{
public:
  // JSON Mapper
  OATPP_CREATE_COMPONENT(std::shared_ptr<oatpp::data::mapping::ObjectMapper>, objectMapper)([]
                                                                                            { return std::make_shared<oatpp::json::ObjectMapper>(); }());

  // Model Servisi
  OATPP_CREATE_COMPONENT(std::shared_ptr<ModelService>, modelService)([]
                                                                      { return std::make_shared<ModelService>(); }());

  // SystemService bileşeni
  OATPP_CREATE_COMPONENT(std::shared_ptr<SystemService>, systemService)([]
                                                                        { return std::make_shared<SystemService>(); }());

  // diğer componentler zaten buradadır
  OATPP_CREATE_COMPONENT(std::shared_ptr<ModelMessagingService>, modelMessagingService)([]
                                                                                        { return std::make_shared<ModelMessagingService>(); }());
};

#endif // AppComponent_hpp
