cmake_minimum_required(VERSION 3.10)
project(MyModelClient)

set(CMAKE_CXX_STANDARD 17)

find_package(CURL REQUIRED)

if (CURL_FOUND)
    include_directories(${CURL_INCLUDE_DIRS})
    add_executable(mymodel_client mymodel_client.cpp)
    target_link_libraries(mymodel_client ${CURL_LIBRARIES})
else()
    message(FATAL_ERROR "libcurl not found.  Make sure it is installed.")
endif()
