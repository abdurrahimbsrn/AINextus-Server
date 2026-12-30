#include "ModelService.hpp"
#include "../client/DockerModelManager.hpp"

#include "operations/scanner/ModelScanner.hpp"

ModelService::ModelService()
{
}

oatpp::Vector<oatpp::Object<ModelDto>> ModelService::getAllModels()
{
    return ModelStore::getInstance().getModels();
}


bool ModelService::operateModel(v_int32 id, ModelOperation opType, const std::string &opName)
{
    auto model = ModelStore::getInstance().getModelById(id);
    if (!model)
    {
        OATPP_LOGe("Service", ("%s işlemi için model bulunamadı. ID: " + std::to_string(id)).c_str(), opName.c_str());
        return false;
    }

    auto handler = ModelHandlerFactory::create(opType, model);
    if (!handler)
    {
        OATPP_LOGe("Service", opName + " işlemi için handler oluşturulamadı.");
        return false;
    }

    if (handler->execute(model))
    {
        OATPP_LOGi("Service", opName + " işlemi başarılı.");
        return true;
    }

    OATPP_LOGe("Service", opName + " işlemi başarısız.");
    ModelScanner::scanDownloadedModels();
    ModelScanner::scanRunningModels();
    return false;
}

bool ModelService::startModel(v_int32 id)
{
    return operateModel(id, ModelOperation::START, "Başlat");
}
bool ModelService::stopModel(v_int32 id)
{
    return operateModel(id, ModelOperation::STOP, "Durdur");
}
bool ModelService::downloadModel(v_int32 id)
{
    return operateModel(id, ModelOperation::DOWNLOAD, "İndir");
}
bool ModelService::deleteModel(v_int32 id)
{
    return operateModel(id, ModelOperation::DELETE, "Sil");
}