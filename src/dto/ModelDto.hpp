#ifndef MODELDTO_HPP
#define MODELDTO_HPP

#include "oatpp/Types.hpp"
#include "oatpp/macro/codegen.hpp"

#include "ContainerDto.hpp" // Include ContainerDto for container-related fields

#include OATPP_CODEGEN_BEGIN(DTO) // required by oatpp


ENUM(ModelStatus, v_int32,
    VALUE(NOTDOWNLOADED, 0, "not_downloaded"),
    VALUE(AVAILABLE, 1, "available"), 
    VALUE(RUNNING, 2, "running")
)

class ModelDto : public oatpp::DTO {
  DTO_INIT(ModelDto, DTO)

  DTO_FIELD(Int32, id);
  DTO_FIELD(String, name);
  DTO_FIELD(Int64, size);
  DTO_FIELD(String, container)="unknown"; // "ollama", "docker", etc.
  DTO_FIELD(String, description);
  DTO_FIELD(Boolean, downloaded)=false;
  DTO_FIELD(Boolean, running)=false; // true if model is running
  DTO_FIELD(Enum<ModelStatus>, status) = ModelStatus::NOTDOWNLOADED; //"available", "not_downloaded", "running", "stopped"
  DTO_FIELD(String, imageName)="unknown";
  DTO_FIELD(Vector<oatpp::Object<ContainerDto>>, containers)=nullptr; // Models can have multiple containers
};

#include OATPP_CODEGEN_END(DTO)

#endif // MODELDTO_HPP
