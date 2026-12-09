add_library(oh_logger STATIC
    logger.cpp
    logger.hpp
)

set_property(TARGET oh_logger PROPERTY CXX_STANDARD 20)
target_include_directories(oh_logger PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(oh_logger PUBLIC fmt::fmt)
target_link_libraries(oh_logger PRIVATE oh_warnings)
