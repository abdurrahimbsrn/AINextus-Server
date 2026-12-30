#ifndef STOP_MODEL_HANDLER_HPP
#define STOP_MODEL_HANDLER_HPP

#include "../../../client/DockerModelManager.hpp"
#include "../../../storage/ModelStore.hpp"
#include "../ModelOperationHandler.hpp"

#include "../../../dto/ContainerDto.hpp"
#include "oatpp/Types.hpp"

class StopModelHandler : public ModelOperationHandler
{
private:
    oatpp::Object<ModelDto> model;

public:
    StopModelHandler(oatpp::Object<ModelDto> _model) : model(_model) {}

    bool execute(oatpp::Object<ModelDto> &model) override
    {

        OATPP_LOGi("StopHandler", "Stoping model: " + model->container);

        auto stopControl = DockerModelManager::stopModel(model->container);

        if (stopControl)
        {
            model->containers->clear();
            return ModelStore::getInstance().setModelStatus(model->id, ModelStatus::AVAILABLE);
        }
        return false;
    }
};

#endif // STOP_MODEL_HANDLER_HPP