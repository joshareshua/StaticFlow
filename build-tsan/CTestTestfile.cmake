# CMake generated Testfile for 
# Source directory: /Users/joshareshua/Documents/projects/static-flow
# Build directory: /Users/joshareshua/Documents/projects/static-flow/build-tsan
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(ring_buffer "/Users/joshareshua/Documents/projects/static-flow/build-tsan/test_ring_buffer")
set_tests_properties(ring_buffer PROPERTIES  _BACKTRACE_TRIPLES "/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;37;add_test;/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;0;")
add_test(mutex_queue "/Users/joshareshua/Documents/projects/static-flow/build-tsan/test_mutex_queue")
set_tests_properties(mutex_queue PROPERTIES  TIMEOUT "180" _BACKTRACE_TRIPLES "/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;38;add_test;/Users/joshareshua/Documents/projects/static-flow/CMakeLists.txt;0;")
