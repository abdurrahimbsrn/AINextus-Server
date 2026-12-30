#ifndef CONTAINERDTO_HPP
#define CONTAINERDTO_HPP

#include "oatpp/Types.hpp"

#include "oatpp/macro/codegen.hpp"

#include OATPP_CODEGEN_BEGIN(DTO) // required by oatpp

class ContainerDto : public oatpp::DTO
{
    DTO_INIT(ContainerDto, DTO)

    DTO_FIELD(Int32, id);
    DTO_FIELD(String, name);
    DTO_FIELD(String, image);
    DTO_FIELD(String, startTime); // ISO 8601 formatta zaman bilgisi
    DTO_FIELD(Boolean, isRunning) = false; // true if container is running
    DTO_FIELD(Int32, port) = 0;            // port number for the container
    DTO_FIELD(String, api) = "unknown";    // API endpoint for the container
    DTO_FIELD(Int32, totalRequests) = 0;   // total requests handled by the container

    ContainerDto() : oatpp::DTO() {
    // Şu anki zamanı ISO 8601 formatında al
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%FT%TZ", std::gmtime(&now_c));
    startTime = oatpp::String(buf);
}
};


#include OATPP_CODEGEN_END(DTO)

#endif // MODEL_HPP
