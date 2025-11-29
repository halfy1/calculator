cmake_minimum_required(VERSION 3.14)
project(Calculator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/Calculator.cpp
    src/ExpressionParser.cpp
    src/PluginManager.cpp
    src/SharedLibrary.cpp
)

add_executable(calc src/main.cpp ${SOURCES})
target_include_directories(calc PRIVATE src)
target_link_libraries(calc dl)

file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/plugins)

set(UNARY_PLUGINS sin cos ln abs sqrt exp)
foreach(plugin ${UNARY_PLUGINS})
    add_library(func${plugin} SHARED plugins/func${plugin}.cpp)
    set_target_properties(func${plugin} PROPERTIES 
        PREFIX ""
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/plugins
    )
    target_link_libraries(func${plugin} m)
endforeach()

set(BINARY_PLUGINS plus minus mul div pow)
foreach(plugin ${BINARY_PLUGINS})
    add_library(operator${plugin} SHARED plugins/operator${plugin}.cpp)
    set_target_properties(operator${plugin} PROPERTIES 
        PREFIX ""
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/plugins
    )
    target_link_libraries(operator${plugin} m)
endforeach()

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)
enable_testing()

add_executable(tests
    tests/test_parser.cpp
    tests/test_calculator.cpp
    tests/test_plugins.cpp
    src/ExpressionParser.cpp
    src/PluginManager.cpp
    src/SharedLibrary.cpp
)

target_include_directories(tests PRIVATE src)
target_link_libraries(tests gtest gtest_main dl)

gtest_discover_tests(tests)