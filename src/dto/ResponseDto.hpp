#ifndef ResponseDto_hpp
#define ResponseDto_hpp

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class ResponseDto : public oatpp::DTO {
  DTO_INIT(ResponseDto, DTO)

  DTO_FIELD(Boolean, success);
  DTO_FIELD(String, message);
};

#include OATPP_CODEGEN_END(DTO)

#endif // ResponseDto_hpp
