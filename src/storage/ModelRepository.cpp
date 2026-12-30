#include "ModelRepository.hpp"
#include "../util/Env.hpp"

ModelRepository::ModelRepository()
{
    m_objectMapper = std::make_shared<oatpp::json::ObjectMapper>();
    loadModelsFromJson();
}

oatpp::Vector<oatpp::Object<ModelDto>> ModelRepository::loadModelsFromJson()
{
    try
    {
        // JSON dosyasından okuma
        std::ifstream file(modelJsonPath);
        if (file.is_open())
        {
            OATPP_LOGi("ModelRepository", "JSON Reading");
            std::stringstream buffer;
            buffer << file.rdbuf();
            std::string jsonStr = buffer.str();
            file.close();

            if (!jsonStr.empty())
            {
                // JSON'u parse etme - typedef kullanarak template hatası önleniyor
                typedef oatpp::Vector<oatpp::Object<ModelDto>> ModelVector;
                auto parsedModels = m_objectMapper->readFromString<ModelVector>(jsonStr);

                if (parsedModels)
                {
                    m_models = parsedModels;
                    OATPP_LOGi("ModelRepository", "Models loaded successful.");
                    fetchRemoteModels(); // Uzak modelleri çek
                    // return m_models;

                    ModelStore::getInstance().setModels(m_models);
                    return nullptr;
                }
            }
        }
        else
        {
            OATPP_LOGi("ModelRepository", "Modeller not loaded!");
            return oatpp::Vector<oatpp::Object<ModelDto>>::createShared(); // Boş liste döndür
        }
    }
    catch (const std::exception &e)
    {
        std::ostringstream msg;
        msg << "JSON okuma hatası: " << e.what();
        OATPP_LOGe("Server", msg.str().c_str());

        OATPP_LOGi("ModelRepository", "Modeller not loaded!") return oatpp::Vector<oatpp::Object<ModelDto>>::createShared(); // Boş liste döndür
    }
}

void ModelRepository::fetchRemoteModels()
{
    // Uzak katalog isteğe bağlıdır: yalnızca AINEXTUS_CATALOG_HOST tanımlıysa kullanılır
    const std::string catalogHost = envOr("AINEXTUS_CATALOG_HOST", "");
    if (catalogHost.empty())
    {
        return;
    }

    try
    {
        // 1. SSL yapılandırması
        auto sslConfig = oatpp::openssl::Config::createDefaultClientConfigShared();

        // Docker içinde certificate sorunları varsa bu satırı açabilirsiniz (sadece geliştirme için)
        // sslConfig->verifyPeer = false;

        // 2. SSL bağlantı sağlayıcı
        auto connectionProvider = oatpp::openssl::client::ConnectionProvider::createShared(
            sslConfig,
            oatpp::network::Address(catalogHost, 443));

        // 3. İstek yürütücü
        auto requestExecutor = oatpp::web::client::HttpRequestExecutor::createShared(
            connectionProvider);

        // 4. API çağrısı için istek başlıkları
        oatpp::web::client::RequestExecutor::Headers headers;
        headers.put("Host", catalogHost.c_str());
        headers.put("User-Agent", "OatppClient/1.0");
        headers.put("Accept", "application/json");
        headers.put("Connection", "close");

        OATPP_LOGi("ModelRepository", "Models are pulled from a remote server...");

        // 5. İsteği gönder - connection'ı manuel olarak almaya gerek yok
        auto response = requestExecutor->execute(
            "GET",
            "/api/get-models.php",
            headers,
            nullptr,
            nullptr // Body yok
        );

        if (response)
        {
            auto statusCode = response->getStatusCode();

            if (response->getStatusCode() == 200)
            {
                auto responseBody = response->readBodyToString();
                if (responseBody)
                {
                    OATPP_LOGi("ModelRepository", "Models retrieved from remote server");

                    parseAndMergeRemoteModels(*responseBody);
                }
            }
            else
            {
                OATPP_LOGe("API", ("HTTP error code:" + std::to_string(response->getStatusCode())).c_str());
                // Hata detaylarını almak için
                auto errorBody = response->readBodyToString();
                if (errorBody)
                {
                    OATPP_LOGe("API", "error detail: %s", errorBody->c_str());
                }
            }
        }
        else
        {
            OATPP_LOGe("API", "Can not connected remote server. Models not retrieved from remote server");
        }
    }
    catch (const std::exception &e)
    {
        OATPP_LOGe("API", "Exception: %s", e.what());
    }
    catch (...)
    {
        OATPP_LOGe("API", "An unknown error occurred.");
    }
}

void ModelRepository::parseAndMergeRemoteModels(const std::string &jsonStr)
{
    try
    {
        // Artık doğrudan array geliyor, stringten arrayi çıkarmaya gerek yok
        typedef oatpp::Vector<oatpp::Object<ModelDto>> ModelVector;
        auto remoteModels = m_objectMapper->readFromString<ModelVector>(jsonStr.c_str());
        if (remoteModels)
        {
            int addedCount = 0;
            // ID kontrolü ve ekleme
            for (auto &remoteModel : *remoteModels)
            {
                if (remoteModel && remoteModel->id)
                {
                    bool exists = false;
                    // Mevcut listede var mı kontrol et
                    for (auto &existing : *m_models)
                    {
                        if (existing && existing->id && existing->id == remoteModel->id)
                        {
                            exists = true;
                            break;
                        }
                    }
                    // Yoksa ekle
                    if (!exists)
                    {
                        m_models->push_back(remoteModel);
                        addedCount++;
                    }
                }
            }
            OATPP_LOGi("ModelRepository", std::to_string(addedCount) + " new models added");
        }
        else
        {
            OATPP_LOGe("API", "Model array not parsed");
        }
    }
    catch (const std::exception &e)
    {
        OATPP_LOGe("API", "Parse error: " + std::string(e.what()));
    }
}

bool ModelRepository::saveModelsToJson(oatpp::Vector<oatpp::Object<ModelDto>> m_models_lastList)
{

    try
    {
        if (!m_models_lastList || m_models_lastList->empty())
        {
           return false;
        }

        typedef oatpp::Vector<oatpp::Object<ModelDto>> ModelVector;
        auto modelsToSave = ModelVector::createShared();

        for (const auto &model : *m_models_lastList)
        {

            // Gerekiyorsa yalnızca belirli alanları doldurulmuş haliyle klonla
            auto newModel = ModelDto::createShared();
            newModel->id = model->id;
            newModel->name = model->name;
            newModel->size = model->size;
            newModel->status = model->status;
            newModel->container = model->container;
            newModel->imageName = model->imageName;
            newModel->description = model->description;
            newModel->downloaded = model->downloaded;
            newModel->running = model->running;
            modelsToSave->push_back(newModel);
        }

        // JSON’a dönüştür
        std::string jsonStr = m_objectMapper->writeToString(modelsToSave);

        // Dosyayı tamamen boşaltmak için önce truncate modunda açıp hemen kapatıyoruz
        {
            std::ofstream clearFile("../src/storage/models.json", std::ios::out | std::ios::trunc);
        }
        // Şimdi tekrar açıp yazıyoruz
        std::ofstream file("../src/storage/models.json", std::ios::out | std::ios::trunc);
        if (file.is_open())
        {
            file << jsonStr;
            file.close();
            OATPP_LOGi("ModelRepository", "Models were saved successfully.");
            return true;
        }
        else
        {
            OATPP_LOGe("ModelService", "Models not saved");
        }
    }
    catch (const std::exception &e)
    {
        std::ostringstream msg;
        msg << "JSON yazma hatası: " << e.what();
        OATPP_LOGe("ModelRepository", msg.str().c_str());
    }

    return false;
}
