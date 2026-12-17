cmake_minimum_required(VERSION 3.20)

project(misis2026f-cpp)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set_property(GLOBAL PROPERTY PREDEFINED_TARGETS_FOLDER "cmake")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_CURRENT_SOURCE_DIR}/bin.dbg)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_CURRENT_SOURCE_DIR}/bin.rel)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${CMAKE_CURRENT_SOURCE_DIR}/bin.relwithdbg)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/prj.thirdparty
    ${CMAKE_CURRENT_SOURCE_DIR}/prj.labs
)

enable_testing()

add_subdirectory(prj.codeforces)
add_subdirectory(prj.labs)
add_subdirectory(prj.test)

add_test(NAME complex COMMAND complex_test)
add_test(NAME complex_io COMMAND complex_io_test)
add_test(NAME rational COMMAND rational_test)
add_test(NAME rational_io COMMAND rational_io_test)
add_test(NAME stacka COMMAND stacka_test)
add_test(NAME stackl COMMAND stackl_test)
add_test(NAME queuea COMMAND queuea_test)
add_test(NAME queuel COMMAND queuel_test)
add_test(NAME arrayd COMMAND arrayd_test)
add_test(NAME arrayt COMMAND arrayt_test)
