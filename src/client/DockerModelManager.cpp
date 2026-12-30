#include "DockerModelManager.hpp"
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <string>
#include <array>
#include <regex>

// İmaj/container adları kabuk komutuna eklendiği için yalnızca Docker'ın
// izin verdiği karakterler kabul edilir (komut enjeksiyonunu önler)
static bool isSafeDockerName(const std::string &name)
{
    static const std::regex pattern(R"([A-Za-z0-9][A-Za-z0-9._/:@-]{0,254})");
    if (std::regex_match(name, pattern))
    {
        return true;
    }
    OATPP_LOGe("DockerModelManager", "Rejected invalid Docker name");
    return false;
}

int DockerModelManager::getFreePort()
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        OATPP_LOGe("PORT", "Socket oluşturulamadı.");
        return -1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = 0; // 0: Sistemin boş port vermesini sağlar

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        OATPP_LOGe("PORT", "Bind başarısız.");
        close(sock);
        return -1;
    }

    socklen_t len = sizeof(addr);
    if (getsockname(sock, (struct sockaddr *)&addr, &len) == -1)
    {
        OATPP_LOGe("PORT", "getsockname başarısız.");
        close(sock);
        return -1;
    }

    int port = ntohs(addr.sin_port);
    close(sock);
    return port;
}

bool DockerModelManager::downloadModel(const std::string &imageName)
{
    if (!isSafeDockerName(imageName))
    {
        return false;
    }
    OATPP_LOGi("DockerModelManager", "Model indiriliyor: " + std::string(imageName.c_str()));

    // Burada Docker API veya benzeri bir yöntemle modeli indirme işlemi yapılır
    int status = std::system(("docker pull " + imageName).c_str());
    if (status == -1)
    {
        OATPP_LOGe("DockerModelManager", "Failed to execute docker pull command");
        return false;
    }
    else if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
    {
        OATPP_LOGe("DockerModelManager", "Docker pull command exited with code %d", WEXITSTATUS(status));
        return false;
    }
    OATPP_LOGi("DockerModelManager", "Model Docker image downloaded successfully");
    return true;
}
int DockerModelManager::startModel(const std::string &imageName)
{
    if (!isSafeDockerName(imageName))
    {
        return -1;
    }

    auto port = getFreePort();
    if (port == -1)
    {
        OATPP_LOGe("DockerModelManager", "No free port available");
        return -1;
    }

    OATPP_LOGi("DockerModelManager", ("Model başlatılıyor: " + std::to_string(port)).c_str());
    OATPP_LOGi("DockerModelManager", ("docker run --rm -d --name " + imageName + " -p 127.0.0.1:" + std::to_string(port) + ":5555 " + imageName + ":latest").c_str());

    auto status = std::system(("docker run --rm -d --label ai_nextus_model=true --name " + imageName + " -p 127.0.0.1:" + std::to_string(port) + ":5555 " + "ainextus/" + imageName + ":latest").c_str());
    if (status == -1)
    {
        OATPP_LOGe("DockerModelManager", "Model Docker container could not be started");
        return -1;
    }
    else if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
    {
        OATPP_LOGe("DockerModelManager", ("Docker run command exited with code " + std::to_string(WEXITSTATUS(status))).c_str());
        return -1;
    }
    OATPP_LOGi("DockerModelManager", "Model Docker container started successfully");
    return port;
}
bool DockerModelManager::stopModel(const std::string &imageName)
{
    if (!isSafeDockerName(imageName))
    {
        return false;
    }
    OATPP_LOGi("DockerModelManager", "Model durduruluyor: " + imageName);

    // Burada Docker API veya benzeri bir yöntemle modeli durdurma işlemi yapılır
    int status = std::system(("docker stop " + imageName).c_str());
    if (status == -1)
    {
        OATPP_LOGe("DockerModelManager", "Failed to execute docker stop command");
        return false;
    }
    else if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
    {
        OATPP_LOGe("DockerModelManager", "Docker stop command exited with code %d", WEXITSTATUS(status));
        return false;
    }
    OATPP_LOGi("DockerModelManager", "Model Docker container stopped successfully");
    return true;
}
bool DockerModelManager::deleteModel(const std::string &imageName)
{
    if (!isSafeDockerName(imageName))
    {
        return false;
    }
    OATPP_LOGi("DockerModelManager", "Model siliniyor: " + imageName);

    // Burada Docker API veya benzeri bir yöntemle modeli silme işlemi yapılır
    int status = std::system(("docker rmi " + imageName).c_str());
    if (status == -1)
    {
        OATPP_LOGe("DockerModelManager", "Failed to execute docker rmi command");
        return false;
    }
    else if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
    {
        OATPP_LOGe("DockerModelManager", "Docker rmi command exited with code %d", WEXITSTATUS(status));
        return false;
    }
    OATPP_LOGi("DockerModelManager", "Model Docker image deleted successfully");
    return true;
}

// Utility function to execute a shell command and capture its output
std::string DockerModelManager::execCommand(const char *cmd)
{
    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
    if (!pipe)
    {
        throw std::runtime_error("popen() failed!");
    }
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
    {
        result += buffer.data();
    }
    return result;
}

bool DockerModelManager::stopAllModels()
{

    std::string cmd = "docker ps -q --filter \"label=ai_nextus_model=true\"";
    std::string ids = execCommand(cmd.c_str());

    std::istringstream iss(ids);
    std::string id;
    while (std::getline(iss, id))
    {
        std::string stopCmd = "docker stop " + id;
        execCommand(stopCmd.c_str());
    }

    return true;
}
std::vector<std::pair<std::string, std::string>> DockerModelManager::getRunningModels()
{
    std::vector<std::pair<std::string, std::string>> runningModels;
    std::string cmd = R"(docker ps --filter label=ai_nextus_model=true --format "{{.Names}} {{.Ports}}")";
    std::string output = execCommand(cmd.c_str());

    std::istringstream iss(output);
    std::string line;
    while (std::getline(iss, line))
    {
        std::istringstream lineStream(line);
        std::string modelName, ports;

        // İlk kelime model adı, geri kalanı port bilgisi
        lineStream >> modelName;
        std::getline(lineStream, ports); // Ports kısmını komple al

        // Regex ile dış portu çek
        std::smatch match;
        std::regex portRegex(R"((\d+)->\d+/tcp)");

        if (std::regex_search(ports, match, portRegex) && match.size() >= 2)
        {
            std::string externalPort = match[1];
            runningModels.emplace_back(modelName, externalPort);
        }
    }

    return runningModels;
}

std::vector<std::string> DockerModelManager::getDownloadedModels()
{
    std::vector<std::string> downloadingModels;
    std::string cmd = "docker images --filter \"dangling=false\" --format \"{{.Repository}}:{{.Tag}}\"";
    std::string output = execCommand(cmd.c_str());

    std::istringstream iss(output);
    std::string modelName;
    while (std::getline(iss, modelName))
    {
        if (!modelName.empty())
        {
            downloadingModels.push_back(modelName);
        }
    }

    return downloadingModels;
}
