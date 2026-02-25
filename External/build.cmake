################################################################################
# Determine triplet

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
	set(TRIPLET_OS "windows")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
	set(TRIPLET_OS "mac")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
	set(TRIPLET_OS "linux")
else()
	message(FATAL_ERROR "Unsupported operating system: ${CMAKE_SYSTEM_NAME}")
endif()

if(CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64" OR CMAKE_SYSTEM_PROCESSOR STREQUAL "x64" OR CMAKE_SYSTEM_PROCESSOR STREQUAL "AMD64")
	set(TRIPLET_ARCH "x64")
elseif(CMAKE_SYSTEM_PROCESSOR STREQUAL "ARM" OR CMAKE_SYSTEM_PROCESSOR STREQUAL "aarch64" OR CMAKE_SYSTEM_PROCESSOR STREQUAL "arm64")
	set(TRIPLET_ARCH "arm64")
else()
	message(FATAL_ERROR "Unsupported architecture: ${CMAKE_SYSTEM_PROCESSOR}")
endif()

set(VCPKG_TARGET_TRIPLET "${TRIPLET_OS}-${TRIPLET_ARCH}" CACHE STRING "VCPKG Target Triplet to use")

if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/overlay_triplets/${VCPKG_TARGET_TRIPLET}.cmake")
	message(STATUS "Detected triplet: ${VCPKG_TARGET_TRIPLET}")
else()
	message(FATAL_ERROR "Triplet not found: ${VCPKG_TARGET_TRIPLET}")
endif()


################################################################################
# build vcpkg

set(VCPKG_ROOT "${CMAKE_CURRENT_LIST_DIR}/vcpkg" CACHE STRING "vcpkg directory")

if(DEFINED REINSTALL_VCPKG)
	if (EXISTS ${VCPKG_ROOT})
		file(REMOVE_RECURSE ${VCPKG_ROOT})
	endif()
endif()

if(NOT EXISTS "${VCPKG_ROOT}")

	# Clone vcpkg from github
	message(STATUS "Cloning vcpkg...")
	set(VCPKG_REPO "https://github.com/microsoft/vcpkg.git")
	# A shallow clone would be better, but some ports fail to build
	# https://github.com/microsoft/vcpkg/issues/25349
	# set(VCPKG_REF "2024.05.24")
	# COMMAND git clone ${VCPKG_REPO} --branch ${VCPKG_REF} --depth 1 ${VCPKG_ROOT}
	execute_process(
		COMMAND git clone ${VCPKG_REPO} ${VCPKG_ROOT}
		WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
		RESULT_VARIABLE result
	)
	if (result)
		message(FATAL_ERROR "Failed to clone vcpkg repository")
	endif()

	message(STATUS "Bootstrapping vcpkg...")
	if (WIN32)
		set(BOOTSTRAP_CMD ".\\bootstrap-vcpkg.bat")
	else()
		set(BOOTSTRAP_CMD "./bootstrap-vcpkg.sh")
	endif()
	execute_process(
		COMMAND ${BOOTSTRAP_CMD} -disableMetrics
		WORKING_DIRECTORY ${VCPKG_ROOT}
		RESULT_VARIABLE result
	)
	if (result)
		message(FATAL_ERROR "Failed to bootstrap vcpkg")
	endif()

	# Install vcpkg ports
	message(STATUS "Installing vcpkg dependencies...")
	execute_process(
		COMMAND ./vcpkg install
				--overlay-triplets=${CMAKE_CURRENT_LIST_DIR}/overlay_triplets
				--triplet=${VCPKG_TARGET_TRIPLET}
				--host-triplet=${VCPKG_TARGET_TRIPLET}
				--overlay-ports=${CMAKE_CURRENT_LIST_DIR}/overlay_ports
				--allow-unsupported
				--x-install-root=${VCPKG_ROOT}/installed
		WORKING_DIRECTORY "${VCPKG_ROOT}"
		RESULT_VARIABLE result
	)
	if (result)
		message(FATAL_ERROR "Failed to install vcpkg dependencies")
	endif()

endif()


################################################################################
# Use vcpkg toolchain

#set(CMAKE_TOOLCHAIN_FILE "${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "vcpkg toolchain")
include(${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake)
