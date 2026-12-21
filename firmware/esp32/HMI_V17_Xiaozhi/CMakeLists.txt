cmake_minimum_required(VERSION 3.16)
set(HMI_GIT_SHA "$ENV{HMI_FW_GIT_SHA}")
if(NOT HMI_GIT_SHA)
  execute_process(
    COMMAND git -c safe.directory=* rev-parse HEAD
    WORKING_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}"
    OUTPUT_VARIABLE HMI_GIT_SHA
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
  )
endif()
if(NOT HMI_GIT_SHA)
  set(HMI_GIT_SHA "unknown")
endif()
string(REGEX REPLACE "[^0-9a-fA-F]" "" HMI_GIT_SHA_CLEAN "${HMI_GIT_SHA}")
if(NOT HMI_GIT_SHA_CLEAN)
  set(HMI_GIT_SHA_CLEAN "unknown")
endif()
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}")
file(WRITE "${CMAKE_BINARY_DIR}/hmi_fw_build_id.h" "#pragma once\n#define HMI_FW_GIT_SHA \"${HMI_GIT_SHA_CLEAN}\"\n")
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
list(APPEND compile_definitions "ARDUINO_USB_CDC_ON_BOOT=1" "ARDUINO_USB_MODE=1")
idf_build_set_property(MINIMAL_BUILD ON)
project(hmi_v17_xiaozhi)
