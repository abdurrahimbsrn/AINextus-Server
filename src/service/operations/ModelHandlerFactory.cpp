#include "ModelHandlerFactory.hpp"
#include "modelOperations/StartModelHandler.hpp"
#include "modelOperations/StopModelHandler.hpp"
#include "modelOperations/DownloadModelHandler.hpp"
#include "modelOperations/DeleteModelHandler.hpp"

// Diğer handler'ları include edin

std::unique_ptr<ModelOperationHandler> ModelHandlerFactory::create(
    ModelOperation operation,
    oatpp::Object<ModelDto> model
) {
    switch(operation) {
        case ModelOperation::START:
            return std::make_unique<StartModelHandler>(model);
        case ModelOperation::STOP:
            return std::make_unique<StopModelHandler>(model);
        case ModelOperation::DOWNLOAD:
            return std::make_unique<DownloadModelHandler>(model);
        case ModelOperation::DELETE:
            return std::make_unique<DeleteModelHandler>(model);
        default:
            return nullptr;
    }
}