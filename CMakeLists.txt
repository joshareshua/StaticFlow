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

set(STATICFLOW_WARNINGS -Wall -Wextra -Wpedantic -Werror -UNDEBUG)

add_library(staticflow INTERFACE)
target_include_directories(staticflow INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(staticflow INTERFACE cxx_std_20)

find_package(Threads REQUIRED)

add_executable(test_ring_buffer tests/test_ring_buffer.cpp)
target_link_libraries(test_ring_buffer PRIVATE staticflow)
target_compile_options(test_ring_buffer PRIVATE ${STATICFLOW_WARNINGS})

add_executable(test_mutex_queue tests/test_mutex_queue.cpp)
target_link_libraries(test_mutex_queue PRIVATE staticflow Threads::Threads)
target_compile_options(test_mutex_queue PRIVATE ${STATICFLOW_WARNINGS})

add_executable(test_spsc_queue_seq_cst tests/test_spsc_queue_seq_cst.cpp)
target_link_libraries(test_spsc_queue_seq_cst PRIVATE staticflow Threads::Threads)
target_compile_options(test_spsc_queue_seq_cst PRIVATE ${STATICFLOW_WARNINGS})

add_executable(test_spsc_queue_acq_rel tests/test_spsc_queue_acq_rel.cpp)
target_link_libraries(test_spsc_queue_acq_rel PRIVATE staticflow Threads::Threads)
target_compile_options(test_spsc_queue_acq_rel PRIVATE ${STATICFLOW_WARNINGS})

add_executable(test_spsc_queue_padded tests/test_spsc_queue_padded.cpp)
target_link_libraries(test_spsc_queue_padded PRIVATE staticflow Threads::Threads)
target_compile_options(test_spsc_queue_padded PRIVATE ${STATICFLOW_WARNINGS})
target_include_directories(test_spsc_queue_padded PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)

add_executable(test_spsc_queue_cached tests/test_spsc_queue_cached.cpp)
target_link_libraries(test_spsc_queue_cached PRIVATE staticflow Threads::Threads)
target_compile_options(test_spsc_queue_cached PRIVATE ${STATICFLOW_WARNINGS})
target_include_directories(test_spsc_queue_cached PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)

enable_testing()
add_test(NAME ring_buffer COMMAND test_ring_buffer)
add_test(NAME mutex_queue COMMAND test_mutex_queue)
add_test(NAME spsc_queue_seq_cst COMMAND test_spsc_queue_seq_cst)
add_test(NAME spsc_queue_acq_rel COMMAND test_spsc_queue_acq_rel)
add_test(NAME spsc_queue_padded COMMAND test_spsc_queue_padded)
add_test(NAME spsc_queue_cached COMMAND test_spsc_queue_cached)
set_tests_properties(mutex_queue PROPERTIES TIMEOUT 180)
set_tests_properties(spsc_queue_seq_cst PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue_acq_rel PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue_padded PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue_cached PROPERTIES TIMEOUT 300)
