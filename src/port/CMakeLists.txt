# ======================================================================
#               dmspi_port Module Configuration
# ======================================================================

# Name of the module
set(DMOD_MODULE_NAME        dmspi_port)

# Version is already set above and used in project()

# Author (should be string)
set(DMOD_AUTHOR_NAME        "Patryk Kubiak")

# Stack size for the module (should be integer)
set(DMOD_STACK_SIZE         1024)

# Path to the DMR file for this module
set(DMOD_DMR_PATH           ${CMAKE_SOURCE_DIR}/dmspi_port.dmr)

# Determine common source files based on CPU family. Every STM32 family
# shares the same SPI register layout (see src/port/stm32_common), so this
# is where a new stm32-family port plugs into the shared implementation
# instead of duplicating it.
set(COMMON_SOURCES "")
if(DMOD_CPU_FAMILY MATCHES "^stm32")
    set(COMMON_SOURCES stm32_common/stm32_common.c)
endif()

# stm32f7: master transfers by DMA (stm32_spi_dma.c) - dmdma 0.4, its lease API
if(DMOD_CPU_FAMILY STREQUAL "esp32s3")
    # transfers by the GDMA (dmdma)
    list(APPEND COMMON_SOURCES esp32s3/esp32s3_spi_dma.c)
endif()
if(DMOD_CPU_FAMILY STREQUAL "stm32f7")
    list(APPEND COMMON_SOURCES stm32_common/stm32_spi_dma.c)
endif()

#
#   dmod_add_library - create a library module
#   it has the same signature as add_library
#   and can be used in the same way after the creation
#   (for example, to link libraries)
#
dmod_add_library(${DMOD_MODULE_NAME} ${DMOD_MODULE_VERSION}
    # List of source files - can include C and C++ files
    ${DMOD_CPU_FAMILY}/port.c
    ${COMMON_SOURCES}
)

if(DMOD_CPU_FAMILY STREQUAL "stm32f7")
    target_compile_definitions(${DMOD_MODULE_NAME} PRIVATE DMSPI_PORT_DMA=1)
endif()

# dmdrvi: headers only - dmspi_types.h numbers the ioctl commands from
# DMDRVI_IOCTL_CUSTOM_BASE.
# One dmod_link_modules() call: each call rewrites the target's version
# requirements file.
# The ESP32-P4 has no dmclk port: its controllers take their clock from HP_SYS_CLKRST themselves.
set(DMSPI_PORT_MODULES
    dm_sw_ring
    dmosi
    dmdrvi@>=2.0
)
if(NOT DMOD_CPU_FAMILY STREQUAL "esp32p4")
    list(APPEND DMSPI_PORT_MODULES dmclk_port)
endif()
if(DMOD_CPU_FAMILY STREQUAL "stm32f7")
    list(APPEND DMSPI_PORT_MODULES dmdma@>=0.4)
elseif(DMOD_CPU_FAMILY STREQUAL "esp32s3")
    list(APPEND DMSPI_PORT_MODULES dmdma)
endif()
dmod_link_modules(${DMOD_MODULE_NAME} ${DMSPI_PORT_MODULES})

target_include_directories(${DMOD_MODULE_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(${DMOD_MODULE_NAME}_if INTERFACE
    ${CMAKE_SOURCE_DIR}/include
)
