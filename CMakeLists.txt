cmake_minimum_required(VERSION 3.16)
project(HigroundController)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(HigroundController
    HigroundController.cpp
    HigroundController.h
    HigroundControllerDetect.cpp
    RGBController_Higround.cpp
    RGBController_Higround.h
)

# Link hidapi if available in OpenRGB dependencies
find_path(HIDAPI_INCLUDE_DIR NAMES hidapi.h PATHS "${CMAKE_SOURCE_DIR}/../OpenRGB/dependencies/hidapi-win/include")
find_library(HIDAPI_LIBRARY NAMES hidapi PATHS "${CMAKE_SOURCE_DIR}/../OpenRGB/dependencies/hidapi-win/x64")
if(HIDAPI_INCLUDE_DIR AND HIDAPI_LIBRARY)
    target_include_directories(HigroundController PRIVATE ${HIDAPI_INCLUDE_DIR})
    target_link_libraries(HigroundController PRIVATE ${HIDAPI_LIBRARY})
endif()
