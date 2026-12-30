cmake_minimum_required(VERSION 3.12)
project(ainextus-server)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(oatpp REQUIRED)
find_package(oatpp-openssl REQUIRED)
find_package(OpenSSL REQUIRED)
#find_package(oatpp-unix REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(ZMQ REQUIRED libzmq)

add_executable(ainextus-server 
  src/main.cpp
  src/controller/ModelController.hpp
  src/controller/CorsController.hpp
  src/service/ModelService.cpp
  src/service/ModelService.hpp
  src/service/ModelMessagingService.cpp
  src/service/ModelMessagingService.hpp
  src/service/SystemService.cpp
  src/service/SystemService.hpp
  src/service/operations/ModelHandlerFactory.hpp
  src/service/operations/ModelHandlerFactory.cpp
  src/service/operations/ModelOperation.hpp
  src/service/operations/ModelOperationHandler.hpp
  src/service/operations/modelOperations/StartModelHandler.hpp
  src/service/operations/modelOperations/StopModelHandler.hpp
  src/service/operations/modelOperations/DownloadModelHandler.hpp
  src/service/operations/modelOperations/DeleteModelHandler.hpp
  src/client/DockerModelManager.hpp
  src/client/DockerModelManager.cpp
  src/client/ZmqModelClient.hpp
  src/client/ZmqModelClient.cpp
  src/dto/ResponseDto.hpp
  src/dto/ModelDto.hpp
  src/dto/ContainerDto.hpp
  src/dto/SystemStatusDto.hpp
  src/storage/models.json
  src/storage/ModelRepository.cpp
  src/storage/ModelRepository.hpp
  src/util/Env.hpp
  src/util/SysInfo.hpp
  src/util/SysInfo.cpp
)

target_link_libraries(ainextus-server
  oatpp::oatpp
  oatpp::oatpp-test
  oatpp::oatpp-openssl
  zmq
)

target_include_directories(ainextus-server PRIVATE
  src/
)