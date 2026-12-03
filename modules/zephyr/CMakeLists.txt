#############################################################################
# Copyright (c) 2023, 2026 KT Elektronik GmbH
#
# This program and the accompanying materials are made available under the
# terms of the Eclipse Public License 2.0 which is available at
# http://eclipse.org.
#
# SPDX-License-Identifier: EPL-2.0
#
# Contributors:
#   Dirk Kaar - initial API and implementation and/or initial documentation
#############################################################################

option(FORTE_MODULE_ZEPHYR "Zephyr RTOS hardware I/O support" OFF)

if (NOT FORTE_MODULE_ZEPHYR)
    return()
endif ()

set(FORTE_ZEPHYR_BASE "" CACHE PATH "Path to Zephyr base directory")
set(FORTE_ZEPHYR_EDT_PICKLE "" CACHE FILEPATH "Path to Zephyr compiled edt.pickle")
set(FORTE_ZEPHYR_BOARD "" CACHE STRING "Zephyr target board name")
set(FORTE_ZEPHYR_FBT_OUTPUT_DIR "" CACHE PATH "Directory where generated ZephyrIO.fbt is written")

if (NOT FORTE_ZEPHYR_EDT_PICKLE OR NOT EXISTS "${FORTE_ZEPHYR_EDT_PICKLE}")
    message(FATAL_ERROR "FORTE_MODULE_ZEPHYR requires FORTE_ZEPHYR_EDT_PICKLE pointing to a valid edt.pickle")
endif ()

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(ZEPHYR_IO_GEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(ZEPHYR_IO_GEN_INC "${ZEPHYR_IO_GEN_DIR}/forte_zephyr_io_gen.inc")

if (FORTE_ZEPHYR_FBT_OUTPUT_DIR)
    set(ZEPHYR_IO_GEN_FBT "${FORTE_ZEPHYR_FBT_OUTPUT_DIR}/ZephyrIO.fbt")
else ()
    set(ZEPHYR_IO_GEN_FBT "${ZEPHYR_IO_GEN_DIR}/ZephyrIO_${FORTE_ZEPHYR_BOARD}.fbt")
endif ()

set(ZEPHYR_IO_GEN_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/scripts/generate_zephyr_io.py")

add_custom_command(
        OUTPUT "${ZEPHYR_IO_GEN_INC}" "${ZEPHYR_IO_GEN_FBT}"
        COMMAND "${Python3_EXECUTABLE}" "${ZEPHYR_IO_GEN_SCRIPT}"
                --zephyr-base "${FORTE_ZEPHYR_BASE}"
                --edt-pickle "${FORTE_ZEPHYR_EDT_PICKLE}"
                --board-name "${FORTE_ZEPHYR_BOARD}"
                --out-inc "${ZEPHYR_IO_GEN_INC}"
                --out-fbt "${ZEPHYR_IO_GEN_FBT}"
        DEPENDS "${FORTE_ZEPHYR_EDT_PICKLE}" "${ZEPHYR_IO_GEN_SCRIPT}"
        COMMENT "Generating ZephyrIO C++ devicetree descriptors and .fbt for ${FORTE_ZEPHYR_BOARD}"
)

add_custom_target(forte_zephyr_io_gen DEPENDS "${ZEPHYR_IO_GEN_INC}" "${ZEPHYR_IO_GEN_FBT}")

add_library(forte-zephyr STATIC)
add_dependencies(forte-zephyr forte_zephyr_io_gen)
set_property(GLOBAL APPEND PROPERTY FORTE_TARGETS forte-zephyr)
target_link_libraries(forte-zephyr PUBLIC forte-core)
target_link_libraries(forte PUBLIC forte-zephyr)
install(TARGETS forte-zephyr EXPORT forte-export)

target_include_directories(forte-zephyr PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/types/include>
)

target_include_directories(forte-zephyr PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/handler
        ${CMAKE_CURRENT_SOURCE_DIR}/handle
        ${ZEPHYR_IO_GEN_DIR}
)

target_sources(forte-zephyr PRIVATE
        types/include/forte/ZephyrIOBase.h
        types/include/forte/ZephyrIO_fbt.h
        types/include/forte/ZephyrWDT_fbt.h
        handler/IODeviceController.h
        handler/IOHandleDescriptor.h
        handler/IOHandleGPIODescriptor.h
        handler/IOHandleADCDescriptor.h
        handler/IOHandlePWMDescriptor.h
        handle/IOHandleGPIO.h
        handle/IOHandleADC.h
        handle/IOHandlePWM.h
        types/src/ZephyrIOBase.cpp
        types/src/ZephyrIO_fbt.cpp
        types/src/ZephyrWDT_fbt.cpp
        handler/IODeviceController.cpp
        handle/IOHandleGPIO.cpp
        handle/IOHandleADC.cpp
        handle/IOHandlePWM.cpp
)
