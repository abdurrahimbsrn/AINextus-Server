#pragma once

#include "../dto/ModelDto.hpp"
#include "oatpp/macro/component.hpp"
#include "oatpp/Types.hpp"
#include "oatpp/base/Log.hpp"

class ModelStore
{
private:
    oatpp::Vector<oatpp::Object<ModelDto>> m_models;
    int totalReq=0;

    // private constructor
    ModelStore() = default;

public:
    static ModelStore &getInstance()
    {
        static ModelStore instance;
        return instance;
    }

    oatpp::Vector<oatpp::Object<ModelDto>> &getModels()
    {
        return m_models;
    }

    void setModels(const oatpp::Vector<oatpp::Object<ModelDto>> &models)
    {
        m_models = models;
    }
    oatpp::Vector<oatpp::Object<ModelDto>> getRunningModels()
    {
        auto runningModels = oatpp::Vector<oatpp::Object<ModelDto>>::createShared();

        if (!m_models)
        {
            OATPP_LOGw("ModelStore", "m_models null!");
            return runningModels;
        }

        OATPP_LOGi("ModelStore", "Toplam model sayısı: " + std::to_string(m_models->size()));

        for (const auto &model : *m_models)
        {
            // 1. Model pointer kontrolü
            if (!model)
            {
                OATPP_LOGw("ModelStore", "Model pointer null!");
                continue;
            }

            // 2. Status field kontrolü
            if (!model->status)
            {
                OATPP_LOGw("ModelStore", "Model status null!");
                continue;
            }

            try
            {
                // 3. Güvenli enum karşılaştırması
                auto statusValue = model->status;
                OATPP_LOGd("ModelStore", "Model " + std::to_string(model->id));

                if (statusValue == ModelStatus::RUNNING)
                {
                    runningModels->push_back(model);
                    OATPP_LOGi("ModelStore", "Running model eklendi: " + std::string(model->name->c_str()));
                }
            }
            catch (const std::exception &e)
            {
                OATPP_LOGe("ModelStore", "Enum karşılaştırma hatası: " + std::string(e.what()));
                continue;
            }
        }

        OATPP_LOGi("ModelStore", "Bulunan running model sayısı: " + std::to_string(runningModels->size()));
        return runningModels;
    }

    oatpp::Vector<oatpp::Object<ModelDto>> getDownloadedModels()
    {
        auto downloadedModels = oatpp::Vector<oatpp::Object<ModelDto>>::createShared();

        if (!m_models)
        {
            OATPP_LOGw("ModelStore", "m_models null!");
            return downloadedModels;
        }

        for (const auto &model : *m_models)
        { // getModels() yerine doğrudan m_models kullan
            if (!model)
            {
                OATPP_LOGw("ModelStore", "Model pointer null!");
                continue;
            }

            if (!model->status)
            {
                OATPP_LOGw("ModelStore", "Model status null!");
                continue;
            }

            try
            {
                auto statusValue = model->status;

                if (statusValue == ModelStatus::AVAILABLE || statusValue == ModelStatus::RUNNING)
                {
                    downloadedModels->push_back(model);
                }
            }
            catch (const std::exception &e)
            {
                OATPP_LOGe("ModelStore", "Enum karşılaştırma hatası: " + std::string(e.what()));
                continue;
            }
        }

        return downloadedModels;
    }

    oatpp::Object<ModelDto> getModelById(v_int32 id)
    {
        if (!m_models)
        {
            return nullptr;
        }
        for (const auto &model : *m_models)
        {
            if (model->id == id)
            {
                return model;
            }
        }
        return nullptr;
    }
    oatpp::Object<ModelDto> getModelByContainer(std::string container)
    {
        if (!m_models)
        {
            return nullptr;
        }
        for (const auto &model : *m_models)
        {
            if (model->container == container)
            {
                return model;
            }
        }
        return nullptr;
    }
    void addModel(const oatpp::Object<ModelDto> &model)
    {
        m_models->push_back(model);
    }

    void clearModels()
    {
        m_models->clear();
    }
    bool setModelStatus(v_int32 id, ModelStatus status)
    {
        oatpp::Object<ModelDto> model = getModelById(id);
        if (model)
        {

            model->status = status;
            if (status == ModelStatus::AVAILABLE)
            {

                model->running = false;
                model->downloaded = true;
            }
            else if (status == ModelStatus::RUNNING)
            {
                model->running = true;
                model->downloaded = true;
            }
            else if (status == ModelStatus::NOTDOWNLOADED)
            {
                model->running = false;
                model->downloaded = false;
            }
            return true;
        }
        return false;
    }
     int getTotalReq()
    {
        return totalReq;
    }
    void increaseReq()
    {
        totalReq++;
    }

    // Kopyalamayı engelle
    ModelStore(const ModelStore &) = delete;
    void operator=(const ModelStore &) = delete;
};
