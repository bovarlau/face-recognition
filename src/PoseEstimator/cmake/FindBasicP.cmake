
# find BasicP
#<NAME>_FOUND
#<NAME>_INCLUDE_DIRS or <NAME>_INCLUDES
#<NAME>_LIBRARIES or <NAME>_LIBRARIES or <NAME>_LIBS
#<NAME>_VERSION
#<NAME>_DEFINITIONS

#variables:
#<NAME>_NAME
#<NAME>_INCLUDE_DIR
#<NAME>_LIBRARIE

set(BasicP_NAME "basicp" CACHE STRING "The BasicP library name")
set(BasicP_VERSION "" CACHE STRING "The BasicP library version")
set(BasicP_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/../")
#message(STATUS "SEETANET_HOME: " $ENV{SEETANET_HOME})
message(STATUS "BasicP default module path: ${BasicP_MODULE_PATH}" )
message(STATUS "BasicP_ROOT_DIR: ${BasicP_ROOT_DIR}")
	
if(BUILD_ANDROID)
	# if(TenniS_ROOT_DIR STREQUAL "")
		# message(SEND_ERROR "Set the path to TenniS root folder in the system variable TenniS_ROOT_DIR ")
	# endif()
	set(TenniS_INCLUDE_DIR "${TenniS_MODULE_PATH}include")
	file(GLOB_RECURSE INCLUDE_FILE
		${TenniS_INCLUDE_DIR}/api/tennis.h)
	if("${INCLUDE_FILE}" STREQUAL "")
		set(TenniS_INCLUDE_DIR "${TenniS_ROOT_DIR}/include")
	endif()
	message(STATUS "TenniS include dir : ${TenniS_INCLUDE_DIR}")
	file(GLOB TenniS_LIBRARY_DEBUG
		${TenniS_MODULE_PATH}${ENV_LIBRARY_DIR}/*${TenniS_NAME}*.so)
	if("${TenniS_LIBRARY_DEBUG}" STREQUAL "")
		file(GLOB TenniS_LIBRARY_DEBUG
		${TenniS_ROOT_DIR}/${ENV_LIBRARY_DIR}/*${TenniS_NAME}*.so)
	endif()
	file(GLOB TenniS_LIBRARY_RELEASE
		${TenniS_MODULE_PATH}${ENV_LIBRARY_DIR}/*${TenniS_NAME}*.so)
	if("${TenniS_LIBRARY_RELEASE}" STREQUAL "")
		file(GLOB TenniS_LIBRARY_RELEASE
		${TenniS_ROOT_DIR}/${ENV_LIBRARY_DIR}/*${TenniS_NAME}*.so)
	endif()
else()
	find_path(BasicP_INCLUDE_DIR
	  NAMES
		api/tennis.h
	  PATHS
		${BasicP_ROOT_DIR}
		${BasicP_MODULE_PATH}
		ENV BasicP_ROOT_DIR
		usr
		usr/local
	  PATH_SUFFIXES
		${ENV_HEADER_DIR})
	
	if("${BasicP_INCLUDE_DIR}" STREQUAL "BasicP_INCLUDE_DIR-NOTFOUND")
		set(BasicP_INCLUDE_DIR "${BasicP_MODULE_PATH}include")
	endif()
		
	find_library(BasicP_LIBRARY_DEBUG
	  NAMES 
		${BasicP_NAME}${BasicP_VERSION}
	  PATHS
		${BasicP_ROOT_DIR}
		${BasicP_MODULE_PATH}
		ENV BasicP_ROOT_DIR
		usr
		usr/local
	  PATH_SUFFIXES
		${ENV_LIBRARY_DIR})
		
	find_library(BasicP_LIBRARY_RELEASE
	  NAMES 
		${BasicP_NAME}${BasicP_VERSION}
	  PATHS
		${BasicP_ROOT_DIR}
		${BasicP_MODULE_PATH}
		ENV BasicP_ROOT_DIR
		usr
		usr/local
	  PATH_SUFFIXES
		${ENV_LIBRARY_DIR})	
endif()

if ("${CONFIGURATION}" STREQUAL "Debug")
	set(BasicP_LIBRARY ${BasicP_LIBRARY_DEBUG})
else()
	set(BasicP_LIBRARY ${BasicP_LIBRARY_RELEASE})
endif()

find_package(PackageHandleStandardArgs)
FIND_PACKAGE_HANDLE_STANDARD_ARGS(${BasicP_NAME}
	FOUND_VAR
		BASICP_FOUND
	REQUIRED_VARS
		BasicP_INCLUDE_DIR
		BasicP_LIBRARY
	FAIL_MESSAGE
		"Could not find BasicP! Try to set the path to BasicP root folder in the system variable BasicP_ROOT_DIR"
)

if(BASICP_FOUND)
	set(BasicP_LIBRARIES ${BasicP_LIBRARY})
	set(BasicP_INCLUDE_DIRS ${BasicP_INCLUDE_DIR})
endif()
message(STATUS "BasicP_FOUND: " ${BASICP_FOUND})


foreach (inc ${BasicP_INCLUDE_DIRS})
    message(STATUS "BasicP include: " ${inc})
endforeach ()
foreach (lib ${BasicP_LIBRARIES})
    message(STATUS "BasicP library: " ${lib})
endforeach ()

