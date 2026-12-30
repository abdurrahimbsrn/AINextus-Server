#ifndef MODEL_OPERATION_HANDLER_HPP
#define MODEL_OPERATION_HANDLER_HPP

#include <oatpp/Types.hpp>
#include "../../dto/ModelDto.hpp"
#include "../../client/DockerModelManager.hpp"

class ModelOperationHandler {
public:
    virtual ~ModelOperationHandler() = default;
    
    /**
     * @brief Model üzerinde operasyonu gerçekleştirir
     * @param model İşlem yapılacak model DTO objesi
     * @return İşlem başarılıysa true, değilse false
     */
    virtual bool execute(oatpp::Object<ModelDto>& model) = 0;

    /**
     * @brief Operasyon sonrası loglama ve temizlik
     */
    virtual void postExecute(const oatpp::Object<ModelDto>& model) {
        OATPP_LOGd("Handler", "Operation completed for model %d", model->id);
    }
    
protected:
    /**
     * Docker operasyonları için ortak metod
     */
    //bool validateContainerStatus(const std::string& containerName) {
    //    return DockerModelManager::isContainerValid(containerName);
    //}
};

#endif // MODEL_OPERATION_HANDLER_HPP