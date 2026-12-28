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

add_executable(test_spsc_queue_stage6 tests/test_spsc_queue_stage6.cpp)
target_link_libraries(test_spsc_queue_stage6 PRIVATE staticflow Threads::Threads)
target_compile_options(test_spsc_queue_stage6 PRIVATE ${STATICFLOW_WARNINGS})
target_include_directories(test_spsc_queue_stage6 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)

add_executable(test_spsc_queue_stage7 tests/test_spsc_queue_stage7.cpp)
target_link_libraries(test_spsc_queue_stage7 PRIVATE staticflow Threads::Threads)
target_compile_options(test_spsc_queue_stage7 PRIVATE ${STATICFLOW_WARNINGS})
target_include_directories(test_spsc_queue_stage7 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)

add_executable(test_spsc_queue_stage8 tests/test_spsc_queue_stage8.cpp)
target_link_libraries(test_spsc_queue_stage8 PRIVATE staticflow Threads::Threads)
target_compile_options(test_spsc_queue_stage8 PRIVATE ${STATICFLOW_WARNINGS})
target_include_directories(test_spsc_queue_stage8 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)

add_executable(test_spsc_queue tests/test_spsc_queue.cpp)
target_link_libraries(test_spsc_queue PRIVATE staticflow Threads::Threads)
target_compile_options(test_spsc_queue PRIVATE ${STATICFLOW_WARNINGS})
target_include_directories(test_spsc_queue PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)

add_executable(test_spsc_randomized tests/test_spsc_randomized.cpp)
target_link_libraries(test_spsc_randomized PRIVATE staticflow)
target_compile_options(test_spsc_randomized PRIVATE ${STATICFLOW_WARNINGS})

add_executable(test_spsc_stress tests/test_spsc_stress.cpp)
target_link_libraries(test_spsc_stress PRIVATE staticflow Threads::Threads)
target_compile_options(test_spsc_stress PRIVATE ${STATICFLOW_WARNINGS})
target_include_directories(test_spsc_stress PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)

add_executable(test_spsc_litmus tests/test_spsc_litmus.cpp)
target_link_libraries(test_spsc_litmus PRIVATE Threads::Threads)
target_compile_options(test_spsc_litmus PRIVATE ${STATICFLOW_WARNINGS})

add_executable(test_external_queues tests/test_external_queues.cpp)
target_link_libraries(test_external_queues PRIVATE staticflow Threads::Threads)
target_compile_options(test_external_queues PRIVATE -UNDEBUG -Wno-deprecated-declarations)
target_include_directories(test_external_queues PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/benchmarks
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rigtorp/..
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/moodycamel
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/atomic_queue_vendor
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/drogalis
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/folly_vendor
    /opt/homebrew/include)

add_executable(spsc_bench benchmarks/spsc_bench.cpp)
target_link_libraries(spsc_bench PRIVATE staticflow Threads::Threads)
target_compile_options(spsc_bench PRIVATE -O3 -UNDEBUG -Wno-deprecated-declarations)
target_include_directories(spsc_bench PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/benchmarks
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/moodycamel
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/atomic_queue_vendor
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/drogalis
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/folly_vendor
    /opt/homebrew/include)

add_executable(spsc_autotune tools/autotune/autotune.cpp)
target_link_libraries(spsc_autotune PRIVATE staticflow Threads::Threads)
target_compile_options(spsc_autotune PRIVATE -O3 -UNDEBUG -Wno-deprecated-declarations)
target_include_directories(spsc_autotune PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/benchmarks
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/moodycamel
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/atomic_queue_vendor
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/drogalis
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/folly_vendor
    /opt/homebrew/include)

add_executable(test_relacy_spsc_model tests/relacy_spsc_model.cpp)
target_include_directories(test_relacy_spsc_model PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party)
target_compile_options(test_relacy_spsc_model PRIVATE -UNDEBUG -Wno-deprecated-declarations)
if(APPLE AND CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|aarch64")
    # Native ARM64 Relacy fibers crash because macOS ucontext is unsupported.
    set_target_properties(test_relacy_spsc_model PROPERTIES OSX_ARCHITECTURES x86_64)
endif()

function(staticflow_add_compile_fail name source)
    add_test(NAME ${name}
        COMMAND ${CMAKE_CXX_COMPILER}
                -std=c++20
                -fsyntax-only
                -I${CMAKE_CURRENT_SOURCE_DIR}/include
                ${CMAKE_CURRENT_SOURCE_DIR}/${source})
    set_tests_properties(${name} PROPERTIES WILL_FAIL TRUE)
endfunction()

staticflow_add_compile_fail(reject_capacity_too_small tests/compile_fail/capacity_too_small.cpp)
staticflow_add_compile_fail(reject_capacity_zero tests/compile_fail/capacity_zero.cpp)
staticflow_add_compile_fail(reject_alignment_not_power_of_two tests/compile_fail/alignment_not_power_of_two.cpp)
staticflow_add_compile_fail(reject_alignment_too_small tests/compile_fail/alignment_too_small.cpp)
staticflow_add_compile_fail(reject_duplicate_layout tests/compile_fail/duplicate_layout.cpp)
staticflow_add_compile_fail(reject_duplicate_capacity tests/compile_fail/duplicate_capacity.cpp)
staticflow_add_compile_fail(reject_conflicting_index tests/compile_fail/conflicting_index.cpp)
staticflow_add_compile_fail(reject_conflicting_layout tests/compile_fail/conflicting_layout.cpp)
staticflow_add_compile_fail(reject_conflicting_order tests/compile_fail/conflicting_order.cpp)
staticflow_add_compile_fail(reject_unknown_policy tests/compile_fail/unknown_policy.cpp)
staticflow_add_compile_fail(reject_not_copy_assignable tests/compile_fail/not_copy_assignable.cpp)
staticflow_add_compile_fail(reject_throwing_destructor tests/compile_fail/throwing_destructor.cpp)
staticflow_add_compile_fail(reject_copy_push_move_only tests/compile_fail/copy_push_move_only.cpp)
staticflow_add_compile_fail(reject_batch_zero tests/compile_fail/batch_zero.cpp)
staticflow_add_compile_fail(reject_duplicate_batch tests/compile_fail/duplicate_batch.cpp)

enable_testing()
add_test(NAME ring_buffer COMMAND test_ring_buffer)
add_test(NAME mutex_queue COMMAND test_mutex_queue)
add_test(NAME spsc_queue_seq_cst COMMAND test_spsc_queue_seq_cst)
add_test(NAME spsc_queue_acq_rel COMMAND test_spsc_queue_acq_rel)
add_test(NAME spsc_queue_padded COMMAND test_spsc_queue_padded)
add_test(NAME spsc_queue_cached COMMAND test_spsc_queue_cached)
add_test(NAME spsc_queue_stage6 COMMAND test_spsc_queue_stage6)
add_test(NAME spsc_queue_stage7 COMMAND test_spsc_queue_stage7)
add_test(NAME spsc_queue_stage8 COMMAND test_spsc_queue_stage8)
add_test(NAME spsc_queue COMMAND test_spsc_queue)
add_test(NAME spsc_randomized COMMAND test_spsc_randomized)
add_test(NAME spsc_stress COMMAND test_spsc_stress)
add_test(NAME spsc_litmus COMMAND test_spsc_litmus)
add_test(NAME relacy_spsc_model COMMAND test_relacy_spsc_model)
add_test(NAME external_queues COMMAND test_external_queues)
set_tests_properties(mutex_queue PROPERTIES TIMEOUT 180)
set_tests_properties(spsc_queue_seq_cst PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue_acq_rel PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue_padded PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue_cached PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue_stage6 PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue_stage7 PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue_stage8 PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_queue PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_randomized PROPERTIES TIMEOUT 300)
set_tests_properties(spsc_stress PROPERTIES TIMEOUT 600)
set_tests_properties(spsc_litmus PROPERTIES TIMEOUT 180)
set_tests_properties(relacy_spsc_model PROPERTIES TIMEOUT 300)
set_tests_properties(external_queues PROPERTIES TIMEOUT 60)
