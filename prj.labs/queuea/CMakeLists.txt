add_library(queuea_lib queuea.cpp queuea.hpp)

target_include_directories(queuea_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)