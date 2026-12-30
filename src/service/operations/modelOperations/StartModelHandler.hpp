#ifndef START_MODEL_HANDLER_HPP
#define START_MODEL_HANDLER_HPP

// #include "ModelService.hpp"
#include "../../../client/DockerModelManager.hpp"
#include "../../../storage/ModelStore.hpp"
#include "../ModelOperationHandler.hpp"

#include "../../../dto/ContainerDto.hpp"
#include "oatpp/Types.hpp"

class StartModelHandler : public ModelOperationHandler
{
private:
    oatpp::Object<ModelDto> model;

public:
    StartModelHandler(oatpp::Object<ModelDto> _model) : model(_model) {}

    bool execute(oatpp::Object<ModelDto> &model) override
    {

        OATPP_LOGi("StartHandler", "Starting model ID: " + model->container);

        // 1. Docker'da modeli başlat
        auto portNumber = DockerModelManager::startModel(model->container);
        if (portNumber == -1)
        {
            OATPP_LOGe("StartHandler", "Failed to start container for model " + model->container);
            return false;
        }

        // 2. Model durumunu güncelle
        ModelStore::getInstance().setModelStatus(model->id, ModelStatus::RUNNING);
        createContainer(model, portNumber);

        OATPP_LOGi("StartHandler", ("Model " + model->container + " started successfully on port " + std::to_string(portNumber))->c_str());

        return true;
    }

    static void createContainer(oatpp::Object<ModelDto> &model, v_int32 portNumber)
    {
        // 3. Container bilgilerini oluştur
        auto container = ContainerDto::createShared();
        container->id = 1;
        container->name = model->name;
        container->image = model->container;
        container->isRunning = true;
        container->port = portNumber;
        container->api = "http://localhost:8300/ainextus/" + model->container;
        container->totalRequests = 0;

        if (!model->containers)
        {
            model->containers = oatpp::Vector<oatpp::Object<ContainerDto>>::createShared();
        }
        else{
            model->containers->clear();
        }
        model->containers->push_back(container);
    }
};

#endif // START_MODEL_HANDLER_HPP