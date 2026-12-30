#ifndef MODEL_HANDLER_FACTORY_HPP
#define MODEL_HANDLER_FACTORY_HPP

#include <memory> // unique_ptr için
#include "ModelOperation.hpp"
#include "ModelOperationHandler.hpp"


class ModelHandlerFactory {
public:
    static std::unique_ptr<ModelOperationHandler> create(
        ModelOperation operation,
        oatpp::Object<ModelDto> model
    );
};

#endif // MODEL_HANDLER_FACTORY_HPP