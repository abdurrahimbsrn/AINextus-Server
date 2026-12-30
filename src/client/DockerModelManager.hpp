#ifndef DOCKERMODELMANAGER_HPP
#define DOCKERMODELMANAGER_HPP

#include <zmq.hpp> // ZMQ kütüphanesi
#include <string>
#include "oatpp/base/Log.hpp"

//Port kontrolü için gerekli kütüphaneler
#include <netinet/in.h> 
#include <sys/socket.h>
#include <unistd.h>


class DockerModelManager {

private:
    //Boş port döner
    static int getFreePort();

    // Bir sistem komutunu yürütmek ve çıktısını yakalamak için yardımcı işlev
    static std::string execCommand(const char* cmd);

public:

    // Modeli başlatır
    static int startModel(const std::string& imageName);

    // Modeli durdurur
    static bool stopModel(const std::string& imageName);

    // Modeli indirir
    static bool downloadModel(const std::string& imageName);

    // Modeli siler
    static bool deleteModel(const std::string& imageName);

    std::string sendDataToModel(zmq::context_t& context, const std::string& base64_image);

    // Tüm modelleri durdurma
    static bool stopAllModels();

    static std::vector<std::pair<std::string, std::string>> getRunningModels();
    static std::vector <std::string> getDownloadedModels();

};
#endif // DOCKERMODELMANAGER_HPP