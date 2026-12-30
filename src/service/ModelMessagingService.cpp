#include "ModelMessagingService.hpp"

ModelMessagingService::ModelMessagingService()
{
    m_zmqClient = std::make_shared<ZmqModelClient>();
}

void ModelMessagingService::sendDataToModel(const std::string &modelContainer, const std::string &message)
{
    OATPP_LOGi("ModelMessagingService", "Attempting to send message to model: " + modelContainer);

    auto model = ModelStore::getInstance().getModelByContainer(modelContainer);

    if (!model)
    {
        OATPP_LOGe("ModelMessagingService", "Model not found for container: " + modelContainer);
        return;
    }

    OATPP_LOGi("ModelMessagingService", "Model found. Container: " + std::string(model->container->c_str()));

    if (!model->running)
    {
        OATPP_LOGe("ModelMessagingService", "Model is not running. Aborting message send.");
        return;
    }

    if (!model->containers || model->containers->empty() || !model->containers->at(0))
    {
        OATPP_LOGe("ModelMessagingService", "Model container info is missing or invalid.");
        return;
    }

    auto mcontainer = model->containers->at(0);
    if (!mcontainer->port)
    {
        OATPP_LOGe("ModelMessagingService", "Model container port is not defined.");
        return;
    }

    std::string address = "tcp://localhost:" + std::to_string(mcontainer->port);
    OATPP_LOGi("ModelMessagingService", "Registering model with address: " + address);

    m_zmqClient->registerModel(modelContainer, address);
    OATPP_LOGi("ModelMessagingService", "Sending message to model: " + message);
    m_zmqClient->sendMessageToModel(modelContainer, message);
    OATPP_LOGi("ModelMessagingService", "Message sent successfully to model: " + modelContainer);
    auto req=model->containers->at(0)->totalRequests;
    model->containers->at(0)->totalRequests=req+1;
    ModelStore::getInstance().increaseReq();
}

std::string ModelMessagingService::getResponseFromModel(const std::string &modelContainer)
{
    OATPP_LOGi("ModelMessagingService", "Attempting to get response from model: " + modelContainer);

    auto model = ModelStore::getInstance().getModelByContainer(modelContainer);

    if (!model)
    {
        OATPP_LOGe("ModelMessagingService", "Model not found for container: " + modelContainer);
        return "";
    }

    if (!model->running)
    {
        OATPP_LOGe("ModelMessagingService", "Model is not running. Cannot retrieve response.");
        return "";
    }

    if (!model->containers || model->containers->empty() || !model->containers->at(0))
    {
        OATPP_LOGe("ModelMessagingService", "Model container info is missing or invalid.");
        return "";
    }

    auto mcontainer = model->containers->at(0);
    if (!mcontainer->port)
    {
        OATPP_LOGe("ModelMessagingService", "Model container port is not defined.");
        return "";
    }

    std::string address = "tcp://localhost:" + std::to_string(mcontainer->port);
    OATPP_LOGi("ModelMessagingService", "Registering model for receiving: " + address);

    m_zmqClient->registerModel(modelContainer, address);
    auto response = m_zmqClient->receiveMessageFromModel(modelContainer);

    OATPP_LOGi("ModelMessagingService", "Received response from model: " + response);
    return response;
}
