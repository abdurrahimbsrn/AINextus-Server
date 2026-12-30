#ifndef MODELCONTROLLER_HPP
#define MODELCONTROLLER_HPP

#include "../dto/ModelDto.hpp"
#include "../service/ModelService.hpp"
#include "../dto/ResponseDto.hpp"

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/macro/component.hpp"
#include "oatpp/json/ObjectMapper.hpp"
#include <iterator>

#include "../service/operations/scanner/ModelScanner.hpp"
#include "../service//ModelMessagingService.hpp"


#include OATPP_CODEGEN_BEGIN(ApiController) // <-- Begin codegen

class ModelController : public oatpp::web::server::api::ApiController
{
private:
  std::shared_ptr<ModelMessagingService> m_modelMessagingService;
public:
  ModelController(OATPP_COMPONENT(std::shared_ptr<ObjectMapper>, objectMapper)
                )
      : oatpp::web::server::api::ApiController(objectMapper)
  {
  }

  // Tüm modelleri döner
  ENDPOINT("GET", "/api/models", getAllModels)
  {

    OATPP_LOGi("Server", "İstek geldi");

    auto models = ModelService::getAllModels(); // oatpp::Vector<oatpp::Object<ModelDto>> döndürüyor
    auto dto = oatpp::Vector<oatpp::Object<ModelDto>>::createShared();

    // Her bir model için dönüşüm yapın
    for (int i = 0; i < models->size(); i++)
    {
      auto model = models[i];

      auto oatppModel = ModelDto::createShared();
      oatppModel->id = model->id;
      oatppModel->name = model->name;
      oatppModel->size = model->size;
      oatppModel->container = model->container;
      oatppModel->description = model->description;
      oatppModel->downloaded = model->downloaded;
      oatppModel->running = model->running;
      oatppModel->status = model->status;

      if (model->containers)
      {
        oatppModel->containers = oatpp::Vector<oatpp::Object<ContainerDto>>::createShared();
        for (auto &container : *model->containers)
        {
          oatppModel->containers->push_back(container);
        }
      }

      dto->push_back(oatppModel);
    }
    return createDtoResponse(Status::CODE_200, dto);
  }

  ENDPOINT("POST", "/api/start-model", startModel,
           BODY_DTO(Object<ModelDto>, modelDto))
  {
    OATPP_LOGi("Server", "Başlatma isteği geldi");
    // İstekten gelen model ID'sini al
    auto modelId = modelDto->id;

    // Burada servisten ilgili modelin başlatılması işlemi yapılabilir
    auto success = ModelService::startModel(modelId);

    // auto response = Object<oatpp::Object<oatpp::Fields<String>>>::createShared();

    if (success)
    {
      auto result = ResponseDto::createShared();
      result->success = true;
      result->message = "Model başlatılıyor";
      return createDtoResponse(Status::CODE_200, result);
    }
    else
    {
      auto result = ResponseDto::createShared();
      result->success = false;
      result->message = "Model çalıştırılamadı";
      return createDtoResponse(Status::CODE_200, result);
    }
  }

  ENDPOINT("POST", "/api/stop-model", stopModel,
           BODY_DTO(Object<ModelDto>, modelDto))
  {
    OATPP_LOGi("Server", "Durdurma isteği geldi");
    // İstekten gelen model ID'sini al
    auto modelId = modelDto->id;

    // Burada servisten ilgili modelin başlatılması işlemi yapılabilir
    auto success = ModelService::stopModel(modelId);

    if (success)
    {
      auto result = ResponseDto::createShared();
      result->success = true;
      result->message = "Model durduruldu";
      return createDtoResponse(Status::CODE_200, result);
    }
    else
    {
      auto result = ResponseDto::createShared();
      result->success = false;
      result->message = "Model durdurulamadı";
      return createDtoResponse(Status::CODE_200, result);
    }
  }

  ENDPOINT("POST", "/api/download-model", downloadModel,
           BODY_DTO(Object<ModelDto>, modelDto))
  {
    OATPP_LOGi("Server", "İndirme isteği geldi");
    // İstekten gelen model ID'sini al
    auto modelId = modelDto->id;

    // Burada servisten ilgili modelin indirilmesi işlemi yapılabilir
    auto success = ModelService::downloadModel(modelId);

    if (success)
    {
      auto result = ResponseDto::createShared();
      result->success = true;
      result->message = "Model indirildi";
      return createDtoResponse(Status::CODE_200, result);
    }
    else
    {
      auto result = ResponseDto::createShared();
      result->success = false;
      result->message = "Model indirilemedi";
      return createDtoResponse(Status::CODE_200, result);
    }
  }
  ENDPOINT("POST", "/api/delete-model", deleteModel,
           BODY_DTO(Object<ModelDto>, modelDto))
  {
    OATPP_LOGi("Server", "Silme isteği geldi");
    // İstekten gelen model ID'sini al
    auto modelId = modelDto->id;

    // Burada servisten ilgili modelin silinmesi işlemi yapılabilir
    auto success = ModelService::deleteModel(modelId);

    if (success)
    {
      auto result = ResponseDto::createShared();
      result->success = true;
      result->message = "Model silindi";
      return createDtoResponse(Status::CODE_200, result);
    }
    else
    {
      auto result = ResponseDto::createShared();
      result->success = false;
      result->message = "Model silinemedi";
      return createDtoResponse(Status::CODE_200, result);
    }
  }
  
};
#include OATPP_CODEGEN_END(ApiController) // <-- End codegen

#endif // MODELCONTROLLER_HPP
