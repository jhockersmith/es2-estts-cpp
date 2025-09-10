cmake_minimum_required(VERSION 3.20)
project(passpredict LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build executable
add_executable(passpredict
    PassPredictor.cpp
)

# Include main project headers
target_include_directories(passpredict PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# Link SGP4/TLE library
target_link_libraries(passpredict PRIVATE sgp4_lib)
