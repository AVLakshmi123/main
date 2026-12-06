
cmake_minimum_required(VERSION 3.28.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(my_lib)

target_sources(app PRIVATE src/main.c)

# Get Zephyr compiler flags
zephyr_get_include_directories_for_lang_as_string(C includes)
zephyr_get_system_include_directories_for_lang_as_string(C system_includes)
zephyr_get_compile_definitions_for_lang_as_string(C definitions)
zephyr_get_compile_options_for_lang_as_string(C options)

if(DEFINED CMAKE_C_COMPILER_TARGET)
    set(target_flag "--target=${CMAKE_C_COMPILER_TARGET}")
endif()

set(external_project_cflags
    "${target_flag} ${includes} ${definitions} ${options} ${system_includes}"
)

include(ExternalProject)

# External library directory
set(LIB_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lib)

# External library build directory
set(LIB_BUILD_DIR ${CMAKE_CURRENT_BINARY_DIR}/lib)

# Static library location
set(LIBRARY_FILE ${LIB_SRC_DIR}/build/libadd.a)

# Header location
set(LIB_INCLUDE_DIR ${LIB_SRC_DIR}/include)

find_program(MAKE_EXECUTABLE make REQUIRED)

ExternalProject_Add(
    lib_project

    PREFIX ${LIB_BUILD_DIR}

    SOURCE_DIR ${LIB_SRC_DIR}
    BINARY_DIR ${LIB_SRC_DIR}

    CONFIGURE_COMMAND ""

    BUILD_COMMAND
        ${MAKE_EXECUTABLE}
        CC=${CMAKE_C_COMPILER}
        AR=${CMAKE_AR}
        "CFLAGS=${external_project_cflags}"

    INSTALL_COMMAND ""

    BUILD_BYPRODUCTS ${LIBRARY_FILE}
)

# Import static library
add_library(add_lib STATIC IMPORTED GLOBAL)

set_target_properties(add_lib PROPERTIES
    IMPORTED_LOCATION ${LIBRARY_FILE}
    INTERFACE_INCLUDE_DIRECTORIES ${LIB_INCLUDE_DIR}
)

add_dependencies(app lib_project)

target_link_libraries(app PUBLIC add_lib)

