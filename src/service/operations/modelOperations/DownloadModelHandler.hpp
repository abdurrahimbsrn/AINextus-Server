#ifndef DOWNLOAD_MODEL_HANDLER_HPP
#define DOWNLOAD_MODEL_HANDLER_HPP

#include "../../../client/DockerModelManager.hpp"
#include "../../../storage/ModelStore.hpp"
#include "../ModelOperationHandler.hpp"

#include "../../../dto/ContainerDto.hpp"
#include "oatpp/Types.hpp"

class DownloadModelHandler : public ModelOperationHandler
{
private:
    oatpp::Object<ModelDto> model;

public:
    DownloadModelHandler(oatpp::Object<ModelDto> _model) : model(_model) {}

    bool execute(oatpp::Object<ModelDto> &model) override
    {

        OATPP_LOGi("DownloadHandler", "Downloading model: " + model->container);

        auto downloadControl = DockerModelManager::downloadModel(model->imageName);
        if (downloadControl)
        {
            return ModelStore::getInstance().setModelStatus(model->id,ModelStatus::AVAILABLE);
        }
        return false;
    }
};

#endif // DOWNLOAD_MODEL_HANDLER_HPP