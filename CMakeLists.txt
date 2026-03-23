cmake_minimum_required(VERSION 3.20)
project(OpenMusicianOS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(OPENMUSICIAN_BUILD_KERNEL "Enable kernel helper targets" ON)
option(OPENMUSICIAN_BUILD_ENGINE "Build audio engine and CLI" ON)

if(OPENMUSICIAN_BUILD_ENGINE)
  add_library(openmusician_engine
    engine/src/notation.cpp
    engine/src/synth.cpp
  )

  target_include_directories(openmusician_engine PUBLIC engine/include)

  add_executable(openmusician_cli engine/src/main_cli.cpp)
  target_link_libraries(openmusician_cli PRIVATE openmusician_engine)
endif()
