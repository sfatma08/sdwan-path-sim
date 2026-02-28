cmake_minimum_required(VERSION 3.20)
project(sdwan_path_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_TESTS "Build tests" ON)

include(FetchContent)
FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

add_library(sdwan_lib
  src/model.cpp
  src/policy.cpp
  src/simulator.cpp
  src/metrics.cpp
  src/scenario.cpp
)
target_include_directories(sdwan_lib PUBLIC include)
target_link_libraries(sdwan_lib PUBLIC nlohmann_json::nlohmann_json)

add_executable(sdwan_sim app/main.cpp)
target_link_libraries(sdwan_sim PRIVATE sdwan_lib)

if(ENABLE_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
