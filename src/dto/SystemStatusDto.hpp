#ifndef SYSTEMSTATUSDTO_HPP
#define SYSTEMSTATUSDTO_HPP

#include "oatpp/Types.hpp"

#include "oatpp/macro/codegen.hpp"

#include OATPP_CODEGEN_BEGIN(DTO) // required by oatpp

class SystemStatusDto : public oatpp::DTO
{
    DTO_INIT(SystemStatusDto, DTO)

    DTO_FIELD(Float32, cpuUsage);
    DTO_FIELD(Float32, ramUsage);
    DTO_FIELD(Int64, diskUsage);
    DTO_FIELD(String, upTime);           
    DTO_FIELD(Int32, runningModels) = 0; 
    DTO_FIELD(Int32, totalRequests) = 0; 
};

#include OATPP_CODEGEN_END(DTO)

#endif // MODEL_HPP
