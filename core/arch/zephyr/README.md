# Building 4diac FORTE for Zephyr OS

The easiest integration into a Zephyr application can be achieved by adding 4diac FORTE to the app's West / CMake
build process as an external project. This has the important benefit that you don't have to discover and set all
the compiler paths, includes, flags, by yourself.

4diac FORTE requires Zephyr OS version 4.5 or later.

## Integrating 4diac FORTE into a Zephyr app

Your app's CMakeLists.txt should be based on this:

```
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 4.5)

# Standard Zephyr package initialization
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(forte_zephyr_app LANGUAGES C CXX)

target_sources(app PRIVATE src/main.cpp)

include(ExternalProject)

set(FORTE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/org.eclipse.4diac.forte")
set(FORTE_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/forte-build")
set(FORTE_MAIN_LIB "${FORTE_BINARY_DIR}/libforte.a")
set(FORTE_LD_FILE "${CMAKE_CURRENT_BINARY_DIR}/forte_libs.ld")
set(FORTE_COLLECT_SCRIPT "${CMAKE_CURRENT_BINARY_DIR}/collect_forte_libs.cmake")

# Auto-detect ccache if available on PATH
find_program(CCACHE_PROGRAM ccache)
set(FORTE_CCACHE_CACHE_ENTRIES "")
if(CCACHE_PROGRAM)
    message(STATUS "Auto-detected ccache for forte_external: ${CCACHE_PROGRAM}")
    set(FORTE_CCACHE_CACHE_ENTRIES "
set(CMAKE_C_COMPILER_LAUNCHER [==[${CCACHE_PROGRAM}]==] CACHE FILEPATH \"\" FORCE)
set(CMAKE_CXX_COMPILER_LAUNCHER [==[${CCACHE_PROGRAM}]==] CACHE FILEPATH \"\" FORCE)
")
endif()

# 1. Extract Zephyr's flags (this strips single-arg $<TARGET_PROPERTY:prop> expressions)
zephyr_get_include_directories_for_lang_as_string(C ZEPHYR_C_INCLUDES)
zephyr_get_include_directories_for_lang_as_string(CXX ZEPHYR_CXX_INCLUDES)

zephyr_get_compile_definitions_for_lang_as_string(C ZEPHYR_C_DEFINES)
zephyr_get_compile_definitions_for_lang_as_string(CXX ZEPHYR_CXX_DEFINES)

zephyr_get_compile_options_for_lang_as_string(C ZEPHYR_C_OPTIONS)
zephyr_get_compile_options_for_lang_as_string(CXX ZEPHYR_CXX_OPTIONS)

set(RAW_C_FLAGS "${CMAKE_C_FLAGS} ${ZEPHYR_C_OPTIONS} ${ZEPHYR_C_DEFINES} ${ZEPHYR_C_INCLUDES}")
set(RAW_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${ZEPHYR_CXX_OPTIONS} ${ZEPHYR_CXX_DEFINES} ${ZEPHYR_CXX_INCLUDES}")

# 2. Use file(GENERATE) to evaluate the remaining $<JOIN:...> and $<TARGET_PROPERTY:compiler,...> expressions
set(FORTE_CACHE_FILE "${CMAKE_CURRENT_BINARY_DIR}/forte_initial_cache.cmake")

file(GENERATE OUTPUT "${FORTE_CACHE_FILE}" CONTENT "
set(CMAKE_SYSTEM_NAME Generic CACHE STRING \"\" FORCE)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY CACHE STRING \"\" FORCE)
set(CMAKE_C_COMPILER [==[${CMAKE_C_COMPILER}]==] CACHE FILEPATH \"\" FORCE)
set(CMAKE_CXX_COMPILER [==[${CMAKE_CXX_COMPILER}]==] CACHE FILEPATH \"\" FORCE)
${FORTE_CCACHE_CACHE_ENTRIES}
set(CMAKE_AR [==[${CMAKE_AR}]==] CACHE FILEPATH \"\" FORCE)
set(CMAKE_RANLIB [==[${CMAKE_RANLIB}]==] CACHE FILEPATH \"\" FORCE)
set(CMAKE_C_FLAGS [==[${RAW_C_FLAGS}]==] CACHE STRING \"\" FORCE)
set(CMAKE_CXX_FLAGS [==[${RAW_CXX_FLAGS}]==] CACHE STRING \"\" FORCE)

# Required by 4diac FORTE for static library linking
set(CMAKE_LINK_LIBRARY_USING_WHOLE_ARCHIVE \"LINKER:--whole-archive\" \"<LINK_ITEM>\" \"LINKER:--no-whole-archive\" CACHE STRING \"\" FORCE)
set(CMAKE_LINK_LIBRARY_USING_WHOLE_ARCHIVE_SUPPORTED TRUE CACHE BOOL \"\" FORCE)
set(CMAKE_LINK_LIBRARY_WHOLE_ARCHIVE_ATTRIBUTES LIBRARY_TYPE=STATIC DEDUPLICATION=YES OVERRIDE=DEFAULT CACHE STRING \"\" FORCE)
")

# 3. Generate a build-time helper script that globs all compiled *.a files
#    and writes a GNU linker script fragment (forte_libs.ld)
file(WRITE "${FORTE_COLLECT_SCRIPT}" "
file(GLOB_RECURSE ALL_FORTE_ARCHIVES \"${FORTE_BINARY_DIR}/*.a\")
list(FILTER ALL_FORTE_ARCHIVES EXCLUDE REGEX \"CMakeFiles/\")
set(LD_CONTENT \"INPUT(\\n\")
foreach(archive IN LISTS ALL_FORTE_ARCHIVES)
    string(APPEND LD_CONTENT \"  \\\"\${archive}\\\"\\n\")
endforeach()
string(APPEND LD_CONTENT \")\\n\")
file(WRITE \"${FORTE_LD_FILE}\" \"\${LD_CONTENT}\")
file(TOUCH \"${FORTE_LD_FILE}\")
")

# Select board-specific FORTE hardware I/O module
set(FORTE_BOARD_MODULE_ARGS "")
if("${BOARD}" STREQUAL "esp32_ethernet_kit" OR "${BOARD}" STREQUAL "wt32_eth01")
    list(APPEND FORTE_BOARD_MODULE_ARGS -DFORTE_MODULE_ESP32ETHERNETKIT=ON)
elseif("${BOARD}" STREQUAL "esp32c3_devkitm")
    list(APPEND FORTE_BOARD_MODULE_ARGS -DFORTE_MODULE_ESP32C3DEVKITM=ON)
elseif("${BOARD}" STREQUAL "teensy41")
    list(APPEND FORTE_BOARD_MODULE_ARGS -DFORTE_MODULE_TEENSY41=ON)
endif()

# 4. Build FORTE and collect all generated .a archives right after compilation
ExternalProject_Add(forte_external
    DEPENDS zephyr_generated_headers
    SOURCE_DIR "${FORTE_SOURCE_DIR}"
    BINARY_DIR "${FORTE_BINARY_DIR}"
    BUILD_ALWAYS 1
    CMAKE_ARGS
        -G "Ninja"
        -C "${FORTE_CACHE_FILE}"
        # FORTE Zephyr Architecture & Library Settings
        -DFORTE_ARCHITECTURE=Zephyr
        -DFORTE_BUILD_EXECUTABLE=OFF
        -DFORTE_TESTS=OFF
        -DFORTE_LOGLEVEL=LOGWARNING
        -DFORTE_SUPPORT_BOOT_FILE=ON
        -DFORTE_BOOT_FILE_LOCATION=/lfs1/forte.fboot
        -DFORTE_COM_ETH=ON
        # Function Block Modules
        -DFORTE_MODULE_CONVERT=OFF
        -DFORTE_MODULE_IEC61131=ON
        -DFORTE_MODULE_ZEPHYR=ON
        ${FORTE_BOARD_MODULE_ARGS}
        -DFORTE_IO=ON
    BUILD_COMMAND ${CMAKE_COMMAND} --build <BINARY_DIR>
          COMMAND ${CMAKE_COMMAND} -P "${FORTE_COLLECT_SCRIPT}"
    INSTALL_COMMAND ""
    BUILD_BYPRODUCTS "${FORTE_MAIN_LIB}" "${FORTE_LD_FILE}"
)

# Ensure forte_external finishes building and generating forte_libs.ld before 'app' links
add_dependencies(app forte_external)

# Include FORTE source and generated headers for main.cpp
target_include_directories(app PRIVATE
    "${FORTE_SOURCE_DIR}/core/include"
    "${FORTE_SOURCE_DIR}/core/arch/common/include"
    "${FORTE_SOURCE_DIR}/core/arch/zephyr/include"
    "${FORTE_BINARY_DIR}/core/include"
    "${FORTE_BINARY_DIR}/include"
    "${FORTE_BINARY_DIR}/core/src_gen"
)

# Pass the generated linker script fragment inside an atomic --whole-archive group
target_link_libraries(app PRIVATE
    "-Wl,--whole-archive,${FORTE_LD_FILE},--no-whole-archive"
)
set_property(TARGET app APPEND PROPERTY LINK_DEPENDS "${FORTE_LD_FILE}")
```

In your app's `prj.conf`, turn on the required C++ support and necessary Zephyr configuration:

```
# C++ & Full Standard Library Support
CONFIG_CPP=y
CONFIG_STD_CPP20=y
CONFIG_REQUIRES_FULL_LIBCPP=y
CONFIG_GLIBCXX_LIBCPP=y
CONFIG_CPP_EXCEPTIONS=n
CONFIG_CPP_RTTI=n

# POSIX Compatibility Layer (used by FORTE threading, mutexes, and sockets)
CONFIG_POSIX_API=y
CONFIG_POSIX_C_LIB_EXT=y
CONFIG_EVENTFD=y

# Dynamic thread creation for 4diac FORTE (default max is 5; FORTE + I/O + resources need ~8+)
CONFIG_DYNAMIC_THREAD=y
CONFIG_DYNAMIC_THREAD_ALLOC=y
CONFIG_POSIX_THREAD_THREADS_MAX=16

CONFIG_INIT_STACKS=y
CONFIG_THREAD_STACK_INFO=y

# Shared Stack & Network Buffer Sizing
CONFIG_MAIN_STACK_SIZE=1536
CONFIG_SYSTEM_WORKQUEUE_STACK_SIZE=2048
CONFIG_NET_RX_STACK_SIZE=2048
CONFIG_NET_TX_STACK_SIZE=1536
CONFIG_NET_MGMT_EVENT_STACK_SIZE=1536

CONFIG_NET_PKT_RX_COUNT=12
CONFIG_NET_PKT_TX_COUNT=6
CONFIG_NET_BUF_RX_COUNT=24
CONFIG_NET_BUF_TX_COUNT=24

# Core IPv4 Networking (Required for 4diac IDE deployment and monitoring over TCP port 61499)
CONFIG_NETWORKING=y
CONFIG_NET_IPV6=n
CONFIG_NET_IPV4=y
CONFIG_NET_TCP=y
CONFIG_NET_UDP=y
CONFIG_NET_ARP=y
CONFIG_NET_SOCKETS=y
CONFIG_NET_PROMISCUOUS_MODE=n

CONFIG_NET_MAX_CONN=8
CONFIG_NET_CONTEXT_RCVTIMEO=y
CONFIG_ZVFS_OPEN_MAX=16
CONFIG_ZVFS_POLL_MAX=16
CONFIG_NET_MAX_CONTEXTS=8

CONFIG_NET_DHCPV4=y
CONFIG_NET_DHCPV4_OPTION_CALLBACKS=y
CONFIG_DNS_RESOLVER=n

CONFIG_ENTROPY_GENERATOR=y

CONFIG_NET_CONNECTION_MANAGER=y

# Minimal Console Logging by Default (boards with ample RAM enable full logging & shell)
CONFIG_PRINTK=y
CONFIG_BOOT_BANNER=y
CONFIG_LOG=y
CONFIG_LOG_MODE_MINIMAL=y

# IO & Watchdog drivers support (CONFIG_ADC_ASYNC is configured per board in boards/*.conf)
CONFIG_GPIO=y
CONFIG_ADC=y
CONFIG_PWM=y
CONFIG_WATCHDOG=y
```

## Implementing and extending a Modular IO Controller Configuration FB

Use the ZephyrIO function block template for modular IO included with the 4diac IDE TypeLibrary to start a controller configuration FB. The FBT is located in `.../TypeLibrary/io/zephyr/ZephyrIO.fbt` of 4diac projects. The exported FB for compiling and linking with FORTE is provided in `src/modules/zephyr/types/ZephyrIO_fbt.*` of the FORTE sources. We recommend that you perform a 4diac IDE Type Export once to familiarize yourself with the non-generated implementation portions in the provided `ZephyrIO_fbt.*` sources. In order to sucessfully do this, run the 4diac IDE Type Export Wizard, and leave the "Overwrite with warning" checkbox unselected, plus when asked whether to perform an overwrite or merge, always choose Merge.

In detail, the header file for Zephyr modular IO controller configuration FBs has to be merged with the following non-automatic sections:

- The includes
- The base class specification
- Removing the executeEvent() override
- The section containing number of IOs, setConfig(), and onStartup()


The compilation unit file in turn to be merged with the following non-automatic sections:

- The includes
- The base class specification
- Removing the executeEvent() override
- The section containing setConfig(), and onStartup()

Next, copy the `.FBT` and `_fbt.*` to match your own board, and seek and replace all uses of `ZephyrIO` in the files to match your new name. Verify that export and merge still gives the expected result.

In order to add the actual IOs of your board configuration, you can look at the differences between ZephyrIO and Esp32EthernetKitIO. The latter has a sample set of GPIO input/output, ADC, and PWM, and it should all be sufficiently self explaining if you know your way around developing applications with the Zephyr OS.

