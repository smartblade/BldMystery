set(TARGET BBLibc)

project(${TARGET})

file(GLOB SOURCES *.cpp ../AnalyticGeometry/*.cpp libjpeg/*.c swig/*.cpp)
# The procedures of Polygon.cpp are in Blade.exe, they use its globals
list(FILTER SOURCES EXCLUDE REGEX "/AnalyticGeometry/Polygon\\.cpp$")

if (BLD_NATIVE)
    enable_language(ASM_MASM)
    list(APPEND SOURCES asmMain.asm)
endif()

add_library(${TARGET} SHARED ${SOURCES})

if (BLD_NATIVE)
    # Generate debug information for asm files
    target_compile_options(
        ${TARGET} PRIVATE $<$<COMPILE_LANGUAGE:ASM_MASM>:/Zi>
    )
    target_include_directories(${TARGET} PRIVATE asm)
    # Struct member alignment
    target_compile_options(${TARGET} PRIVATE "/Zp4")
    target_compile_definitions(
        ${TARGET} PRIVATE WINDOWS_IGNORE_PACKING_MISMATCH BLD_NATIVE
    )
    set(EXPORT_FUNCTIONS_FILE "${PROJECT_SOURCE_DIR}/asm/export.def")
    target_link_options(${TARGET} PRIVATE "/DEF:${EXPORT_FUNCTIONS_FILE}")
    set_property(
        TARGET ${TARGET} APPEND PROPERTY LINK_DEPENDS ${EXPORT_FUNCTIONS_FILE}
    )
    # stderr of bicrt.dll in the unchanged sources of libjpeg
    set_source_files_properties(
        libjpeg/jerror.c PROPERTIES
        COMPILE_OPTIONS "/FI${PROJECT_SOURCE_DIR}/bicrt_stdio.h"
    )
endif()

target_compile_definitions(
    ${TARGET} PRIVATE
    BBLIBC_LIB_EXPORT
    _CRT_NONSTDC_NO_DEPRECATE
    _CRT_SECURE_NO_DEPRECATE
)
target_include_directories(${TARGET} PRIVATE ${BOD_COMMON_INCLUDE_DIR})
target_link_directories(${TARGET} PRIVATE ${BOD_EXTERNAL_LIB_DIR})
target_link_libraries(
    ${TARGET} PRIVATE
    python15
    Raster
)
set_target_properties(
    ${TARGET} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${BOD_RUNTIME_DIR}
)
