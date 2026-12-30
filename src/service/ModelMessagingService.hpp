#ifndef MODELMESSAGINGSERVICE_HPP
#define MODELMESSAGINGSERVICE_HPP

//#include "../dto/ModelDto.hpp"
//#include "oatpp/Types.hpp"
//#include "oatpp/base/Log.hpp"
//
//#include "oatpp/web/client/HttpRequestExecutor.hpp"
//#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
//#include <fstream>
//#include <sstream>
//#include <iostream>
//
#include "../client/ZmqModelClient.hpp"
#include "../storage/ModelStore.hpp"
//#include "../storage/ModelRepository.hpp"
//#include "operations/ModelHandlerFactory.hpp"

class ModelMessagingService
{
public:
  ModelMessagingService();

  void sendDataToModel(const std::string &modelName, const std::string &message);
  std::string getResponseFromModel(const std::string &modelName);
  int totalReq;
private:
  std::shared_ptr<ZmqModelClient> m_zmqClient;
};

#endif // MODELMESSAGINGSERVICE_HPP