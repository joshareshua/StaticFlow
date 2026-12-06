cmake_minimum_required(VERSION 3.16)

project(staticflow LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Assertions must stay enabled. Release flags inject -DNDEBUG; drop it so a
# non-Debug config cannot silently disable the tests.
if(NOT MSVC)
    foreach(flags_var IN ITEMS
            CMAKE_CXX_FLAGS_RELEASE
            CMAKE_CXX_FLAGS_RELWITHDEBINFO
            CMAKE_CXX_FLAGS_MINSIZEREL)
        string(REPLACE "-DNDEBUG" "" ${flags_var} "${${flags_var}}")
    endforeach()
endif()

add_library(staticflow INTERFACE)
target_include_directories(staticflow INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(staticflow INTERFACE cxx_std_20)

add_executable(test_ring_buffer tests/test_ring_buffer.cpp)
target_link_libraries(test_ring_buffer PRIVATE staticflow)
target_compile_options(test_ring_buffer PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    -UNDEBUG
)

enable_testing()
add_test(NAME ring_buffer COMMAND test_ring_buffer)
