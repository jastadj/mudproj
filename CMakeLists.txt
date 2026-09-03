set(PROJ_NAME "mudproj")
CMAKE_MINIMUM_REQUIRED(VERSION 3.15)
PROJECT(${PROJ_NAME} CXX C)
set(CMAKE_CXX_STANDARD 17)

# Set the Build Output directory
if(NOT DEFINED BUILDOUTPUT_DIR)
	set(BUILDOUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}")
endif()
set(CMAKE_INSTALL_PREFIX ${BUILDOUTPUT_DIR})

# SOCKPP
set(sockpp_install_dir "${CMAKE_BINARY_DIR}/sockpp/install")
set(sockpp_DIR "${sockpp_install_dir}/lib/cmake/sockpp")
find_package(sockpp REQUIRED)
include_directories(${sockpp_install_dir}/include)

# JSON
include_directories(${CMAKE_SOURCE_DIR}/thirdparty/json-3.12.0/single_include)

# MODULES
add_subdirectory(modules)

# APP
add_subdirectory(app)

include(GNUInstallDirs)