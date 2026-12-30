#ifndef ZMQMODELCLIENT_HPP
#define ZMQMODELCLIENT_HPP

#include <zmq.hpp>
#include <unordered_map>
#include <string>
#include <memory>
#include <mutex>
#include "oatpp/base/Log.hpp"

class ZmqModelClient {

private:
    zmq::context_t context;
    std::unordered_map<std::string, std::shared_ptr<zmq::socket_t>> modelSockets;
    std::mutex socketMutex;

public:
    // Default constructor'ı açıkça declare edin
    ZmqModelClient();
    
    // Destructor da ekleyin (best practice)
    ~ZmqModelClient() = default;
    
    // Kopyalama engellendi
    ZmqModelClient(const ZmqModelClient&) = delete;
    ZmqModelClient& operator=(const ZmqModelClient&) = delete;
    
    // Move constructor ve assignment (isteğe bağlı ama önerilen)
    ZmqModelClient(ZmqModelClient&&) = default;
    ZmqModelClient& operator=(ZmqModelClient&&) = default;
    
    void registerModel(const std::string& modelId, const std::string& endpoint);
    void sendMessageToModel(const std::string& modelName, const std::string& message);
    std::string receiveMessageFromModel(const std::string& modelName);
};

#endif // ZMQMODELCLIENT_HPP