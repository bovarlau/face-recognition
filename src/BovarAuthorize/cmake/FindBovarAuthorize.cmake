
# find BovarAuthorize
#<NAME>_FOUND
#<NAME>_INCLUDE_DIRS or <NAME>_INCLUDES
#<NAME>_LIBRARIES or <NAME>_LIBRARIES or <NAME>_LIBS
#<NAME>_VERSION
#<NAME>_DEFINITIONS

#variables:
#<NAME>_NAME
#<NAME>_INCLUDE_DIR
#<NAME>_LIBRARIE

set(BovarAuthorize_NAME "BovarAuthorize" CACHE STRING "The bovar authorize library name")
set(BovarAuthorize_VERSION "" CACHE STRING "The bovar authorize library version")
#set(BOVAR_AUTHORIZE_FULL_NAME ${BovarAuthorize_NAME}${BovarAuthorize_VERSION}${ENV_SUFFIX} CACHE STRING "The BovarAuthorize library full name")
set(BovarAuthorize_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/../")
message(STATUS "BOVAR_AUTHORIZE_HOME: " ${BovarAuthorize_MODULE_PATH})
#message(STATUS "BOVAR_AUTHORIZE_HOME: " ${BovarAuthorize_MODULE_PATH})
if(BUILD_ANDROID)
	# if(SeetaAuthorize_ROOT_DIR STREQUAL "")
		# message(SEND_ERROR "Set the path to SeetaAuthorize root folder in the system variable SeetaAuthorize_ROOT_DIR ")
	# endif()
	message(STATUS "find ENV_LIBRARY_DIR: " ${ENV_LIBRARY_DIR})
	set(SeetaAuthorize_INCLUDE_DIR "${SeetaAuthorize_MODULE_PATH}include")
	file(GLOB_RECURSE INCLUDE_FILE
		${SeetaAuthorize_INCLUDE_DIR}/SeetaLANLock.h)
	if("${INCLUDE_FILE}" STREQUAL "")
		set(SeetaAuthorize_INCLUDE_DIR "${SeetaAuthorize_ROOT_DIR}/include")
	endif()
	message(STATUS "SeetaAuthorize include dir : ${SeetaAuthorize_INCLUDE_DIR}")
	file(GLOB SEETA_AUTHORIZE_LIBRARY_DEBUG
		${SeetaAuthorize_MODULE_PATH}${ENV_LIBRARY_DIR}/*${SeetaAuthorize_NAME}*d.a)
	if("${SEETA_AUTHORIZE_LIBRARY_DEBUG}" STREQUAL "")
		file(GLOB SEETA_AUTHORIZE_LIBRARY_DEBUG
		${SeetaAuthorize_ROOT_DIR}/${ENV_LIBRARY_DIR}/*${SeetaAuthorize_NAME}*d.a)
	endif()
	file(GLOB SEETA_AUTHORIZE_LIBRARY_RELEASE
		${SeetaAuthorize_MODULE_PATH}${ENV_LIBRARY_DIR}/*${SeetaAuthorize_NAME}*.a)
	if("${SEETA_AUTHORIZE_LIBRARY_RELEASE}" STREQUAL "")
		file(GLOB SEETA_AUTHORIZE_LIBRARY_RELEASE
		${SeetaAuthorize_ROOT_DIR}/${ENV_LIBRARY_DIR}/*${SeetaAuthorize_NAME}*.a)
	endif()
else()
	find_path(BovarAuthorize_INCLUDE_DIR
	  NAMES
		BovarLANLock.h BovarLockVerifyLAN.h BovarLockFunction.h model_helper.h 
	  PATHS
		${BovarAuthorize_ROOT_DIR}
		${BovarAuthorize_MODULE_PATH}
		ENV BovarAuthorize_ROOT_DIR
		usr
		usr/local
	  PATH_SUFFIXES
		${ENV_HEADER_DIR})

	find_library(BOVAR_AUTHORIZE_LIBRARY_DEBUG
	  NAMES 
		${BovarAuthorize_NAME}${BovarAuthorize_VERSION}d
	  PATHS
		${BovarAuthorize_ROOT_DIR}
		${BovarAuthorize_MODULE_PATH}
		ENV BovarAuthorize_ROOT_DIR
		usr
		usr/local
	  PATH_SUFFIXES
		${ENV_LIBRARY_DIR})

	find_library(BOVAR_AUTHORIZE_LIBRARY_RELEASE
	  NAMES 
		${BovarAuthorize_NAME}${BovarAuthorize_VERSION}
	  PATHS
		${BovarAuthorize_ROOT_DIR}
		${BovarAuthorize_MODULE_PATH}
		ENV BovarAuthorize_ROOT_DIR
		usr
		usr/local
	  PATH_SUFFIXES
		${ENV_LIBRARY_DIR})
endif()	

if ("${CONFIGURATION}" STREQUAL "Debug")
	set(BovarAuthorize_LIBRARY ${BOVAR_AUTHORIZE_LIBRARY_DEBUG})
else()
	set(BovarAuthorize_LIBRARY ${BOVAR_AUTHORIZE_LIBRARY_RELEASE})
endif()
message(STATUS "BovarAuthorize_LIBRARY : " ${BovarAuthorize_LIBRARY})
find_package(PackageHandleStandardArgs)
FIND_PACKAGE_HANDLE_STANDARD_ARGS(${BovarAuthorize_NAME}
	FOUND_VAR
		BovarAuthorize_FOUND
	REQUIRED_VARS
		BovarAuthorize_INCLUDE_DIR
		BovarAuthorize_LIBRARY
	FAIL_MESSAGE
		"Could not find bovar authorize!try to set the path to BovarAuthorize root folder in the system variable BovarAuthorize_ROOT_DIR "
)

if(BovarAuthorize_FOUND)
	set(BovarAuthorize_LIBRARIES ${BovarAuthorize_LIBRARY})
	set(BovarAuthorize_INCLUDE_DIRS ${BovarAuthorize_INCLUDE_DIR})
endif()

message(STATUS "BOVAR_AUTHORIZE_FOUND: " ${BovarAuthorize_FOUND})


foreach (inc ${BovarAuthorize_INCLUDE_DIRS})
    message(STATUS "BovarAuthorize include: " ${inc})
endforeach ()
foreach (lib ${BovarAuthorize_LIBRARIES})
    message(STATUS "BovarAuthorize library: " ${lib})
endforeach ()

