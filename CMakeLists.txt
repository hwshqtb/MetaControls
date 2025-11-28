cmake_minimum_required(VERSION 3.16)

project(MetaControls LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INSTALL_PREFIX "${CMAKE_SOURCE_DIR}/install")

include_directories(include)
add_subdirectory(src)

#if(MetaControls_EXAMPLES)
    add_subdirectory(examples)
#endif()

include(GNUInstallDirs)