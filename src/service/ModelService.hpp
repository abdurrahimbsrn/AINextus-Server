#ifndef MODELSERVICE_HPP
#define MODELSERVICE_HPP


#include "oatpp/network/tcp/client/ConnectionProvider.hpp"

#include "operations/ModelHandlerFactory.hpp"

class ModelService
{
public:
  ModelService();

  static oatpp::Vector<oatpp::Object<ModelDto>> getAllModels();
  static bool startModel(v_int32);
  static bool stopModel(v_int32);
  static bool downloadModel(v_int32 id);
  static bool deleteModel(v_int32 id);

private:

  static bool operateModel(v_int32 id, ModelOperation opType, const std::string& opName);
};

#endif // MODELSERVICE_HPP