cmake_minimum_required(VERSION 3.20)
project(Bitvanta VERSION 0.2.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(BITVANTA_BUILD_TESTS "Build Bitvanta host tests" OFF)
option(BITVANTA_STRICT_WARNINGS "Enable strict Bitvanta warnings" ON)
option(BITVANTA_BUILD_MODULE_SOURCE_CHECKS "Compile preserved module sources" OFF)
option(BITVANTA_BUILD_ARCHIVED_MODULE_TESTS "Run preserved module tests" OFF)
option(BITVANTA_BUILD_INT128_REFERENCE_TESTS "Build tests that require compiler 128-bit integers" OFF)

set(BITVANTA_SOURCES
    src/mask_first_run_u32.c
    src/mask_longest_run_u32.c
    src/xorshift16.c
    src/xorshift64.c
    src/xorshift_star32.c
    src/permute_xor_rotate_u32.c
    src/bitreversal_index_u32.c
    src/prbs7_step.c
    src/prbs15_step.c
    src/prbs31_step.c
    src/permutation_parity_u32.c
    src/bitplane_extract_u32.c
    src/bitplane_insert_u32.c
    src/block_bitwidth_u32.c
    src/hamming_similarity.c
    src/bit_transition.c
    src/bitset_find_first_zero_u32.c
    src/bitset_find_first_one_u32.c
    src/compare_swap_u32.c
    src/distance_hamming_bytes_u32.c
    src/nibble_sum_u32.c
    src/byte_sum_u32.c
    src/byte_xor_u32.c
    src/bitstuff_count_u32.c
    src/bitstuff_needed_u32.c
    src/bitstuff_remove_count_u32.c
    src/watchdog_task_missing_mask_u32.c
    src/cdc_gray_pointer_encode_u32.c
    src/cdc_gray_pointer_decode_u32.c
    src/bit_insert_u64.c)

add_library(bitvanta STATIC ${BITVANTA_SOURCES})
add_library(Bitvanta::Bitvanta ALIAS bitvanta)
set_target_properties(bitvanta PROPERTIES
    EXPORT_NAME Bitvanta
    C_STANDARD 99
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO)
target_compile_features(bitvanta PUBLIC c_std_99)
target_include_directories(bitvanta
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
if(BITVANTA_STRICT_WARNINGS)
    if(MSVC)
        target_compile_options(bitvanta PRIVATE /W4 /WX)
    else()
        target_compile_options(bitvanta PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endif()

install(TARGETS bitvanta EXPORT BitvantaTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/bitvanta/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/bitvanta)
install(EXPORT BitvantaTargets FILE BitvantaTargets.cmake NAMESPACE Bitvanta::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Bitvanta)
configure_package_config_file(cmake/BitvantaConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/BitvantaConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Bitvanta)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/BitvantaConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/BitvantaConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/BitvantaConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Bitvanta)

if(BITVANTA_BUILD_TESTS)
    enable_testing()
    file(GLOB BITVANTA_PUBLIC_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/bitvanta/*.h")
    foreach(public_header IN LISTS BITVANTA_PUBLIC_HEADERS)
        get_filename_component(header_name "${public_header}" NAME)
        get_filename_component(header_stem "${public_header}" NAME_WE)
        set(header_source "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${header_stem}.c")
        file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
        file(WRITE "${header_source}" "#include <bitvanta/${header_name}>\nint main(void) { return 0; }\n")
        set(header_target "bitvanta_header_${header_stem}")
        add_executable("${header_target}" "${header_source}")
        target_link_libraries("${header_target}" PRIVATE Bitvanta::Bitvanta)
        target_compile_features("${header_target}" PRIVATE c_std_99)
        if(BITVANTA_STRICT_WARNINGS)
            if(MSVC)
                target_compile_options("${header_target}" PRIVATE /W4 /WX)
            else()
                target_compile_options("${header_target}" PRIVATE -Wall -Wextra -Wpedantic -Werror)
            endif()
        endif()
        add_test(NAME "Bitvanta::header_${header_stem}" COMMAND "${header_target}")
    endforeach()

    include(CheckLanguage)
    check_language(CXX)
    if(CMAKE_CXX_COMPILER)
        enable_language(CXX)
        add_executable(bitvanta_test_cpp_headers tests/test_cpp_headers.cpp)
        target_link_libraries(bitvanta_test_cpp_headers PRIVATE Bitvanta::Bitvanta)
        set_target_properties(bitvanta_test_cpp_headers PROPERTIES CXX_STANDARD 98 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
        if(BITVANTA_STRICT_WARNINGS)
            if(MSVC)
                target_compile_options(bitvanta_test_cpp_headers PRIVATE /W4 /WX)
            else()
                target_compile_options(bitvanta_test_cpp_headers PRIVATE -Wall -Wextra -Wpedantic -Werror)
            endif()
        endif()
        add_test(NAME Bitvanta::cpp_headers COMMAND bitvanta_test_cpp_headers)
    endif()

    file(GLOB BITVANTA_TEST_SOURCES CONFIGURE_DEPENDS tests/*.c)
    foreach(test_source IN LISTS BITVANTA_TEST_SOURCES)
        get_filename_component(test_name "${test_source}" NAME_WE)
        set(test_target "bitvanta_test_${test_name}")
        add_executable("${test_target}" "${test_source}")
        target_link_libraries("${test_target}" PRIVATE Bitvanta::Bitvanta)
        target_compile_features("${test_target}" PRIVATE c_std_99)
        if(BITVANTA_STRICT_WARNINGS)
            if(MSVC)
                target_compile_options("${test_target}" PRIVATE /W4 /WX /UNDEBUG)
                target_compile_definitions("${test_target}" PRIVATE _CRT_SECURE_NO_WARNINGS)
            else()
                target_compile_options("${test_target}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
            endif()
        endif()
        add_test(NAME "Bitvanta::unit_${test_name}" COMMAND "${test_target}")
    endforeach()
endif()

if(BITVANTA_BUILD_MODULE_SOURCE_CHECKS OR BITVANTA_BUILD_ARCHIVED_MODULE_TESTS)
    file(GLOB_RECURSE BITVANTA_MODULE_SOURCES CONFIGURE_DEPENDS tests/oracle/legacy_modules/*/src/*.c)
    file(GLOB BITVANTA_MODULE_INCLUDE_DIRS CONFIGURE_DEPENDS LIST_DIRECTORIES true
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/include")
    if(BITVANTA_BUILD_MODULE_SOURCE_CHECKS AND BITVANTA_MODULE_SOURCES)
        add_library(bitvanta_module_sources OBJECT EXCLUDE_FROM_ALL ${BITVANTA_MODULE_SOURCES})
        target_include_directories(bitvanta_module_sources PRIVATE include ${BITVANTA_MODULE_INCLUDE_DIRS} tests/legacy_compat)
        target_compile_features(bitvanta_module_sources PRIVATE c_std_99)
        if(BITVANTA_STRICT_WARNINGS)
            if(MSVC)
                target_compile_options(bitvanta_module_sources PRIVATE /W4 /WX)
            else()
                target_compile_options(bitvanta_module_sources PRIVATE -Wall -Wextra -Wpedantic -Werror)
            endif()
        endif()
    endif()
endif()

if(BITVANTA_BUILD_TESTS AND BITVANTA_BUILD_ARCHIVED_MODULE_TESTS)
    file(GLOB_RECURSE BITVANTA_ARCHIVED_TESTS CONFIGURE_DEPENDS tests/oracle/legacy_modules/*/tests/*.c)
    foreach(test_source IN LISTS BITVANTA_ARCHIVED_TESTS)
        get_filename_component(test_dir "${test_source}" DIRECTORY)
        get_filename_component(module_dir "${test_dir}" DIRECTORY)
        file(GLOB module_sources "${module_dir}/src/*.c")
        if(NOT module_sources)
            continue()
        endif()
        file(READ "${test_source}" test_contents)
        if(test_contents MATCHES "__int128|__uint128_t" AND NOT BITVANTA_BUILD_INT128_REFERENCE_TESTS)
            continue()
        endif()
        file(RELATIVE_PATH relative_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules" "${test_source}")
        string(REGEX REPLACE "[^A-Za-z0-9_]" "_" test_name "${relative_test}")
        string(SHA1 target_hash "${relative_test}")
        string(SUBSTRING "${target_hash}" 0 10 target_hash)
        set(test_target "bitvanta_module_${target_hash}")
        set(snapshot_dir "${CMAKE_CURRENT_BINARY_DIR}/legacy_snapshots/${target_hash}")
        file(MAKE_DIRECTORY "${snapshot_dir}")
        file(READ "${test_source}" test_contents)
        string(REGEX REPLACE "(#include[ \t]*[<\"])([^>\"\n]*/)?pc_([A-Za-z0-9_]+)\\.h[>\"]" "#include <bitvanta/\\3.h>" test_contents "${test_contents}")
        string(REGEX REPLACE "(#include[ \t]*)\"([^\"\n]*/)?([A-Za-z0-9_]+)\\.h\"" "#include <bitvanta/\\3.h>" test_contents "${test_contents}")
        string(REPLACE "pc_" "bitvanta_" test_contents "${test_contents}")
        string(REPLACE "bitvanta_experiment_" "bitvanta_" test_contents "${test_contents}")
        string(REPLACE "_experiment" "" test_contents "${test_contents}")
        set(snapshot_test "${snapshot_dir}/test.c")
        file(WRITE "${snapshot_test}" "${test_contents}")
        set(snapshot_sources "")
        foreach(module_source IN LISTS module_sources)
            file(READ "${module_source}" module_contents)
            string(REGEX REPLACE "(#include[ \t]*[<\"])([^>\"\n]*/)?pc_([A-Za-z0-9_]+)\\.h[>\"]" "#include <bitvanta/\\3.h>" module_contents "${module_contents}")
            string(REGEX REPLACE "(#include[ \t]*)\"([^\"\n]*/)?([A-Za-z0-9_]+)\\.h\"" "#include <bitvanta/\\3.h>" module_contents "${module_contents}")
            string(REPLACE "pc_" "bitvanta_" module_contents "${module_contents}")
            string(REPLACE "bitvanta_experiment_" "bitvanta_" module_contents "${module_contents}")
            string(REPLACE "_experiment" "" module_contents "${module_contents}")
            get_filename_component(module_stem "${module_source}" NAME_WE)
            set(snapshot_source "${snapshot_dir}/${module_stem}.c")
            file(WRITE "${snapshot_source}" "${module_contents}")
            list(APPEND snapshot_sources "${snapshot_source}")
        endforeach()
        add_executable("${test_target}" "${snapshot_test}" ${snapshot_sources})
        target_link_libraries("${test_target}" PRIVATE Bitvanta::Bitvanta)
        target_include_directories("${test_target}" PRIVATE include)
        target_compile_features("${test_target}" PRIVATE c_std_99)
        if(BITVANTA_STRICT_WARNINGS)
            if(MSVC)
                target_compile_options("${test_target}" PRIVATE /W4 /WX /UNDEBUG)
            else()
                target_compile_options("${test_target}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
            endif()
        endif()
        add_test(NAME "Bitvanta::module_${test_name}" COMMAND "${test_target}")
    endforeach()
endif()
