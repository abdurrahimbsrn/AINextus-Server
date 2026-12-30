#include "ZmqModelClient.hpp"

ZmqModelClient::ZmqModelClient()
    : context(1) // 1 thread
{
}
// Kayıtlı model socket'larını tutar
// Her model için ayrı bir socket oluşturur ve endpoint'e bağlanır
// Model ID'si ile endpoint'i eşleştirir
// Eğer model zaten kayıtlıysa, yeni socket oluşturmaz
// Socket'lar thread-safe olacak şekilde mutex kullanır

void ZmqModelClient::registerModel(const std::string &modelName, const std::string &endpoint)
{
    OATPP_LOGi("ZmqModelClient", ("Registering model: " + modelName + " at " + endpoint).c_str());
    try
    {
        std::lock_guard<std::mutex> lock(socketMutex);
        if (modelSockets.find(modelName) != modelSockets.end())
            return;

        auto socket = std::make_shared<zmq::socket_t>(context, ZMQ_REQ);
        socket->connect(endpoint);
        modelSockets[modelName] = socket;
        OATPP_LOGi("ZmqModelClient", ("Model registered: " + modelName + " at " + endpoint).c_str());
    }
    catch (const zmq::error_t &e)
    {
        OATPP_LOGe("ZmqModelClient", "ZeroMQ socket oluşturulamadı: %s", e.what());
    }
}

void ZmqModelClient::sendMessageToModel(const std::string &modelName, const std::string &message)
{
    OATPP_LOGi("ZmqModelClient", ("Sending message to model: " + modelName + " with message: " + message).c_str());
    try
    {

        std::lock_guard<std::mutex> lock(socketMutex);
        auto it = modelSockets.find(modelName);
        if (it == modelSockets.end())
            throw std::runtime_error("Model not registered");

        zmq::message_t request(message.begin(), message.end());
        it->second->send(request, zmq::send_flags::none);
    }
    catch (const zmq::error_t &e)
    {
        OATPP_LOGe("ZmqModelClient", "Message sending failed: %s", e.what());
        throw std::runtime_error("Message sending failed");
    }
}

std::string ZmqModelClient::receiveMessageFromModel(const std::string &modelName)
{

    try
    {
        std::lock_guard<std::mutex> lock(socketMutex);
        auto it = modelSockets.find(modelName);
        if (it == modelSockets.end())
            throw std::runtime_error("Model not registered");

        zmq::message_t reply;
        it->second->recv(reply, zmq::recv_flags::none);
        return std::string(static_cast<char *>(reply.data()), reply.size());
    }
    catch (const zmq::error_t &e)
    {
        OATPP_LOGe("ZmqModelClient", "Message receiving failed: %s", e.what());
        throw std::runtime_error("Message receiving failed");
    }
}