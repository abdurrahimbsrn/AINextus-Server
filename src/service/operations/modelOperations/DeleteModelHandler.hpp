#ifndef DELETE_MODEL_HANDLER_HPP
#define DELETE_MODEL_HANDLER_HPP

#include "../../../client/DockerModelManager.hpp"
#include "../../../storage/ModelStore.hpp"
#include "../ModelOperationHandler.hpp"

#include "../../../dto/ContainerDto.hpp"
#include "oatpp/Types.hpp"

class DeleteModelHandler : public ModelOperationHandler
{
private:
    oatpp::Object<ModelDto> model;

public:
    DeleteModelHandler(oatpp::Object<ModelDto> _model) : model(_model) {}

    bool execute(oatpp::Object<ModelDto> &model) override
    {

        OATPP_LOGi("DeleteHandler", "Deleting model: " + model->container);

        auto deleteControl = DockerModelManager::deleteModel(model->imageName);

        if (deleteControl)
        {
            return ModelStore::getInstance().setModelStatus(model->id, ModelStatus::NOTDOWNLOADED);
        }
        return false;
    }
};

#endif // DELETE_MODEL_HANDLER_HPP