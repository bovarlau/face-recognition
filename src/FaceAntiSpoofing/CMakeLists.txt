cmake_minimum_required(VERSION 2.8)
set(BovarFaceAntiSpoofingX_NAME "BovarFaceAntiSpoofingX" CACHE STRING "The BovarFaceAntiSpoofingX library name")
set(BovarFaceAntiSpoofingX_VERSION_MAJOR "1")
set(BovarFaceAntiSpoofingX_VERSION_MINOR "0")
set(BovarFaceAntiSpoofingX_VERSION_SINOR "0")
set(BovarFaceAntiSpoofingX_VERSION "${BovarFaceAntiSpoofingX_VERSION_MAJOR}${BovarFaceAntiSpoofingX_VERSION_MINOR}${BovarFaceAntiSpoofingX_VERSION_SINOR}")
project(${BovarFaceAntiSpoofingX_NAME}${BovarFaceAntiSpoofingX_VERSION})
# set(CMAKE_VERBOSE_MAKEFILE on)

set(SOLUTION_DIR ${CMAKE_CURRENT_SOURCE_DIR})

# option for shared or static
set(TARGET "SHARED" CACHE STRING "SHARED or STATIC" FORCE)
# option for BovarAuthorize
option(BOVAR_AUTHORIZE "Using bovar authorize" OFF)
option(BOVAR_MODEL_ENCRYPT "Using model encrypt" ON)
# option for build android
option(BUILD_ANDROID "Buid android" OFF)
message(STATUS "Build android: " ${BUILD_ANDROID})

# gether moduls
list(APPEND CMAKE_MODULE_PATH ${SOLUTION_DIR}/cmake)
list(APPEND CMAKE_MODULE_PATH ${SOLUTION_DIR}/../build/cmake)
message(STATUS "CMAKE_MODULE_PATH: ${CMAKE_MODULE_PATH}")

# install dir
set(CMAKE_INSTALL_PREFIX ${SOLUTION_DIR}/../build CACHE STRING "set install prefix" FORCE)
set(BOVAR_INSTALL_PATH "" CACHE STRING "bovar install path")
if(BOVAR_INSTALL_PATH STREQUAL "")
else()
	set(CMAKE_INSTALL_PREFIX ${BOVAR_INSTALL_PATH} CACHE STRING "set install prefix" FORCE)
endif()
message(STATUS "cmake install prefix: ${CMAKE_INSTALL_PREFIX}")

# set base flags
set(CMAKE_CFLAGS "${CMAKE_C_FLAGS} -fvisibility=hidden -w")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fvisibility=hidden -w -std=c++11")

# option for platform
set(PLATFORM "x64" CACHE STRING "auto, x86 or x64")
set(CONFIGURATION "Debug" CACHE STRING "Debug or Release")

# env
include(LOCAL_ENV)
include(INC_ORZ)

if(BOVAR_AUTHORIZE)
	add_definitions(-DBOVAR_AUTO_ENCRYPT)
	#set(BOVAR_AUTO_ENCRYPT ON)
	message(STATUS "Bovar Authorize: ON")
else()
	message(STATUS "Bovar Authorize: OFF")
endif()

if(BOVAR_MODEL_ENCRYPT)
	add_definitions(-DBOVAR_MODEL_ENCRYPT)
	#set(BOVAR_MODEL_ENCRYPT ON)
	message(STATUS "Bovar Model Encrypt: ON")
else()
	message(STATUS "Bovar Model Encrypt: OFF")
endif()

if(BOVAR_AUTHORIZE)
	message(STATUS "BovarAuthorize: " ${BOVAR_AUTHORIZE})
elseif()
endif ()

if (BOVAR_MODEL_ENCRYPT)
   message(STATUS "BovarModelEncrypt: " ${BOVAR_MODEL_ENCRYPT})
endif ()

if ("${PLATFORM}" STREQUAL "x86")
    message(STATUS "Platform: " ${PLATFORM})
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m32")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -m32")
elseif ("${PLATFORM}" STREQUAL "x64")
    message(STATUS "Platform: " ${PLATFORM})
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m64")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -m64")
else()
	message(STATUS "Platform: " ${PLATFORM})
endif()

if ("${CONFIGURATION}" STREQUAL "Debug")
    message(STATUS "Configuration: " ${CONFIGURATION})
    set(CMAKE_CX_FLAGS "${CMAKE_CX_FLAGS} -O0 -g -ggdb")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g -ggdb")
else()
    message(STATUS "Configuration: " ${CONFIGURATION})
    set(CMAKE_CX_FLAGS "${CMAKE_CX_FLAGS} -O3")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")
endif()

add_subdirectory(${SOLUTION_DIR}/FaceAntiSpoofingX)
if(NOT BUILD_ANDROID)
	#add_subdirectory(${SOLUTION_DIR}/example)
endif()
