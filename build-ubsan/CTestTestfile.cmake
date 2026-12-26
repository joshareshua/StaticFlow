# CMake generated Testfile for 
# Source directory: /Users/joshareshua/Documents/projects/static-flow
# Build directory: /Users/joshareshua/Documents/projects/static-flow/build-ubsan
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(ring_buffer "/Users/joshareshua/Documents/projects/static-flow/build-ubsan/test_ring_buffer")
set_tests_properties(ring_buffer PROPERTIES  _BACKTRACE_TRIPLES "/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;55;add_test;/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;0;")
add_test(mutex_queue "/Users/joshareshua/Documents/projects/static-flow/build-ubsan/test_mutex_queue")
set_tests_properties(mutex_queue PROPERTIES  TIMEOUT "180" _BACKTRACE_TRIPLES "/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;56;add_test;/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;0;")
add_test(spsc_queue_seq_cst "/Users/joshareshua/Documents/projects/static-flow/build-ubsan/test_spsc_queue_seq_cst")
set_tests_properties(spsc_queue_seq_cst PROPERTIES  TIMEOUT "300" _BACKTRACE_TRIPLES "/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;57;add_test;/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;0;")
add_test(spsc_queue_acq_rel "/Users/joshareshua/Documents/projects/static-flow/build-ubsan/test_spsc_queue_acq_rel")
set_tests_properties(spsc_queue_acq_rel PROPERTIES  TIMEOUT "300" _BACKTRACE_TRIPLES "/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;58;add_test;/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;0;")
add_test(spsc_queue_padded "/Users/joshareshua/Documents/projects/static-flow/build-ubsan/test_spsc_queue_padded")
set_tests_properties(spsc_queue_padded PROPERTIES  TIMEOUT "300" _BACKTRACE_TRIPLES "/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;59;add_test;/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;0;")
add_test(spsc_queue_cached "/Users/joshareshua/Documents/projects/static-flow/build-ubsan/test_spsc_queue_cached")
set_tests_properties(spsc_queue_cached PROPERTIES  TIMEOUT "300" _BACKTRACE_TRIPLES "/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;60;add_test;/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;0;")
