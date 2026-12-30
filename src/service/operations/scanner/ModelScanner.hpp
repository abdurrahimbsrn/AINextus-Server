#ifndef MODEL_SCANNER_HPP
#define MODEL_SCANNER_HPP

#include "../../../client/DockerModelManager.hpp"
#include "../../../storage/ModelStore.hpp"
#include "../ModelOperationHandler.hpp"
#include "../modelOperations/StartModelHandler.hpp"

#include "oatpp/Types.hpp"

class ModelScanner
{
private:
    oatpp::Object<ModelDto> model;

    static std::string normalizeImageName(const std::string &name)
    {
        if (name.find("ainextus/") == 0 && name.rfind(":latest") == name.size() - 7)
        {
            return name.substr(9, name.size() - 9 - 7); // remove "ainextus/" and ":latest"
        }
        return name;
    }

public:
    ModelScanner(oatpp::Object<ModelDto> _model) : model(_model) {}

    static bool scanRunningModels()
    {
        OATPP_LOGd("ModelScanner", "Scanning running models...");

        auto runningModels = DockerModelManager::getRunningModels();
        auto allModelsPtr = ModelStore::getInstance().getModels();
        auto runningModelsPtr = ModelStore::getInstance().getRunningModels();

        if (!allModelsPtr || !runningModelsPtr)
        {
            OATPP_LOGe("ModelScanner", "ModelStore returned nullptr for models or runningModels.");
            return false;
        }

        // 1. If no models are running but system thinks some are
        if (runningModels.empty())
        {
            OATPP_LOGd("ModelScanner", "No models detected as running. Resetting statuses...");

            for (auto &model : *runningModelsPtr)
            {
                OATPP_LOGd("ModelScanner", "Marking model [" + model->name + "] as AVAILABLE.");
                ModelStore::getInstance().setModelStatus(model->id, ModelStatus::AVAILABLE);
            }

            return true;
        }

        // 2. Detected running models not marked as RUNNING
        for (const auto &[containerName, externalPort] : runningModels)
        {
            for (auto &model : *allModelsPtr)
            {
                if (normalizeImageName(model->imageName) == normalizeImageName(containerName))
                {
                    int portNum = 0;
                    try
                    {
                        portNum = std::stoi(externalPort);
                    }
                    catch (const std::exception &e)
                    {
                        OATPP_LOGe("ModelScanner", "Failed to convert externalPort to int: %s", e.what());
                        continue;
                    }
                    OATPP_LOGd("ModelScanner", "Marking model [" + model->name + "] as RUNNING and create container by port number [" + externalPort + "].");
                    StartModelHandler::createContainer(model, portNum);
                    ModelStore::getInstance().setModelStatus(model->id, ModelStatus::RUNNING);
                }
            }
        }

        // 3. Models marked RUNNING but not detected in Docker
        std::unordered_set<std::string> runningModelNames;
        for (const auto &modelInfo : runningModels)
        {
            runningModelNames.insert(modelInfo.first); // sadece isim
        }

        for (auto &model : *allModelsPtr)
        {
            if (model->status == ModelStatus::RUNNING &&
                runningModelNames.find(normalizeImageName(model->imageName)) == runningModelNames.end())
            {
                OATPP_LOGd("ModelScanner", "Model [" + model->name + "] is not running in Docker but marked as RUNNING. Resetting to AVAILABLE.");
                ModelStore::getInstance().setModelStatus(model->id, ModelStatus::AVAILABLE);
            }
        }

        return true;
    }

    static bool scanDownloadedModels()
    {
        OATPP_LOGd("ModelScanner", "Scanning downloaded models...");

        auto downloadedModels = DockerModelManager::getDownloadedModels();
        auto allModelsPtr = ModelStore::getInstance().getModels();
        auto downloadedModelsPtr = ModelStore::getInstance().getDownloadedModels();

        if (!allModelsPtr || !downloadedModelsPtr)
        {
            OATPP_LOGe("ModelScanner", "ModelStore returned nullptr for models or downloadedModels.");
            return false;
        }

        // 1. No images downloaded but models marked as downloaded
        if (downloadedModels.empty())
        {
            OATPP_LOGd("ModelScanner", "No models detected as downloaded. Resetting statuses...");

            for (auto &model : *downloadedModelsPtr)
            {
                OATPP_LOGd("ModelScanner", "Marking model [" + model->name + "] as NOTDOWNLOADED.");
                ModelStore::getInstance().setModelStatus(model->id, ModelStatus::NOTDOWNLOADED);
            }

            return true;
        }

        // 2. Models downloaded but not marked as AVAILABLE
        for (const auto &modelName : downloadedModels)
        {
            for (auto &model : *allModelsPtr)
            {
                if (model->status == ModelStatus::NOTDOWNLOADED && model->imageName == modelName)
                {
                    OATPP_LOGd("ModelScanner", "Model [" + model->name + "] found downloaded in Docker. Updating status to AVAILABLE.");
                    ModelStore::getInstance().setModelStatus(model->id, ModelStatus::AVAILABLE);
                }
            }
        }

        // 3. Models marked as AVAILABLE but image not in Docker
        std::unordered_set<std::string> downloadedModelSet(downloadedModels.begin(), downloadedModels.end());

        for (auto &model : *allModelsPtr)
        {
            if ((model->status == ModelStatus::AVAILABLE || model->status == ModelStatus::RUNNING) &&
                downloadedModelSet.find(model->imageName) == downloadedModelSet.end())
            {
                OATPP_LOGd("ModelScanner", "Model [" + model->name + "] marked as AVAILABLE but not found in Docker. Resetting to NOTDOWNLOADED.");
                ModelStore::getInstance().setModelStatus(model->id, ModelStatus::NOTDOWNLOADED);
            }
        }

        return true;
    }
};

#endif
