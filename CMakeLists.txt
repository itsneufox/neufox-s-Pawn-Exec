cmake_minimum_required(VERSION 3.19)

set(EXEC_VERSION "1.0.0" CACHE STRING "SA-MP Exec Plugin release version")
if(NOT EXEC_VERSION MATCHES "^[0-9]+\\.[0-9]+\\.[0-9]+$")
	message(FATAL_ERROR "EXEC_VERSION must use MAJOR.MINOR.PATCH format (got '${EXEC_VERSION}')")
endif()

option(EXEC_BUILD_32BIT "Build the 32-bit plugin used by 32-bit SA-MP servers" OFF)
if(EXEC_BUILD_32BIT AND UNIX AND NOT APPLE)
	set(CMAKE_CXX_FLAGS_INIT "${CMAKE_CXX_FLAGS_INIT} -m32")
endif()

project(samp-exec-plugin LANGUAGES CXX VERSION ${EXEC_VERSION})

set(EXEC_VERSION ${PROJECT_VERSION})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

configure_file(
	"${CMAKE_CURRENT_SOURCE_DIR}/src/version.hpp.in"
	"${CMAKE_CURRENT_BINARY_DIR}/version.hpp"
	@ONLY
)

set(EXEC_OMP_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/omp-sdk" CACHE PATH
	"Path to the open.mp SDK checkout")
set(EXEC_SAMP_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/samp-sdk" CACHE PATH
	"Path to the SA-MP plugin SDK checkout")

if(NOT EXISTS "${EXEC_OMP_SDK_DIR}/CMakeLists.txt")
	message(FATAL_ERROR
		"Could not find the open.mp SDK. Initialise the submodules or set EXEC_OMP_SDK_DIR.")
endif()

if(NOT EXISTS "${EXEC_SAMP_SDK_DIR}/plugincommon.h")
	message(FATAL_ERROR
		"Could not find the SA-MP plugin SDK. Initialise the submodules or set EXEC_SAMP_SDK_DIR.")
endif()

if(POLICY CMP0167)
	cmake_policy(SET CMP0167 OLD)
endif()
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

add_subdirectory("${EXEC_OMP_SDK_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/omp-sdk")

add_library(${PROJECT_NAME} SHARED
	src/exec-component.cpp
	src/exec-main.cpp
	src/exec-native.cpp
	src/samp-amx.cpp
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
	HAVE_STDINT_H=1
	PAWN_CELL_SIZE=32
)

if(WIN32)
	target_compile_definitions(${PROJECT_NAME} PRIVATE WIN32)
	target_sources(${PROJECT_NAME} PRIVATE exec.def)
	set_target_properties(${PROJECT_NAME} PROPERTIES
		PREFIX ""
		OUTPUT_NAME "exec"
		PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
		MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
	)
else()
	target_compile_definitions(${PROJECT_NAME} PRIVATE LINUX)
	set_target_properties(${PROJECT_NAME} PROPERTIES
		PREFIX ""
		OUTPUT_NAME "exec"
	)
endif()

if(MSVC)
	target_compile_options(${PROJECT_NAME} PRIVATE /W4 /permissive- /MP)
elseif(UNIX)
	target_compile_options(${PROJECT_NAME} PRIVATE -fvisibility=hidden -Wall -Wextra -pedantic)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/src
	${CMAKE_CURRENT_BINARY_DIR}
	${EXEC_SAMP_SDK_DIR}
	${EXEC_OMP_SDK_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE OMP-SDK)

set_target_properties(${PROJECT_NAME} PROPERTIES
	LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
	RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
	ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
	SKIP_BUILD_RPATH TRUE
	BUILD_WITH_INSTALL_RPATH TRUE
	INSTALL_RPATH "$ORIGIN"
)

install(TARGETS ${PROJECT_NAME}
	RUNTIME DESTINATION plugins
	LIBRARY DESTINATION plugins
	ARCHIVE DESTINATION plugins
)
install(FILES include/exec.inc DESTINATION pawno/include)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
	set(EXEC_ARCH "x64")
else()
	set(EXEC_ARCH "x86")
endif()

if(WIN32)
	set(EXEC_PLATFORM "windows")
else()
	set(EXEC_PLATFORM "linux")
endif()

set(EXEC_PACKAGE_NAME "samp-exec-plugin-${EXEC_PLATFORM}-${EXEC_ARCH}-${EXEC_VERSION}")
message(STATUS "Building ${PROJECT_NAME} ${EXEC_VERSION} for ${EXEC_PLATFORM} ${EXEC_ARCH}")
message(STATUS "Package name: ${EXEC_PACKAGE_NAME}")
