# Compile-time checks only. An object library, because there is nothing to link or run: building it
# is the test.
add_library(overheaven_static_tests OBJECT application_concept.cpp)

set_property(TARGET overheaven_static_tests PROPERTY CXX_STANDARD 20)
target_link_libraries(overheaven_static_tests PRIVATE overheaven::engine oh_warnings)
