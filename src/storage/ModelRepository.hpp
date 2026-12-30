#ifndef MODELREPOSITORY_HPP
#define MODELREPOSITORY_HPP

#include "../dto/ModelDto.hpp"
#include "ModelStore.hpp"
#include "oatpp/Types.hpp"
#include "oatpp/json/ObjectMapper.hpp"
#include "oatpp/base/Log.hpp"
#include <fstream>
#include <sstream>

// Libraries for fetching remote models
#include "oatpp/macro/component.hpp"
#include "oatpp/web/client/HttpRequestExecutor.hpp"
#include "oatpp-openssl/client/ConnectionProvider.hpp"
#include "oatpp/web/client/ApiClient.hpp"
#include "oatpp/network/Server.hpp"


class ModelRepository
{
private:
  oatpp::Vector<oatpp::Object<ModelDto>> m_models; // In-memory list of models
  std::shared_ptr<oatpp::json::ObjectMapper> m_objectMapper;
  const std::string modelJsonPath = "../src/storage/models.json";
  void fetchRemoteModels();
  void parseAndMergeRemoteModels(const std::string &jsonStr);

public:
  ModelRepository();

  oatpp::Vector<oatpp::Object<ModelDto>> loadModelsFromJson();
  bool saveModelsToJson(oatpp::Vector<oatpp::Object<ModelDto>> m_models);
};

#endif // MODELREPOSITORY_HPP
