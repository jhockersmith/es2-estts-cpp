cmake_minimum_required(VERSION 3.10)
project(EagleSAT)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
)

# Add library for SGP4/TLE
add_library(sgp4_lib STATIC
    src/SGP4.cpp
    src/TLE.cpp
)

# Add main executable
add_executable(EagleSAT
    src/main.cpp
    src/Satellite.cpp
    src/Observer.cpp
    src/PassInfo.cpp
)

# Link library
target_link_libraries(EagleSAT sgp4_lib)
