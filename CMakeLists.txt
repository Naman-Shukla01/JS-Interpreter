cmake_minimum_required(VERSION 3.12)
project(cpp-js-runtime LANGUAGES CXX C)

# Set C++ Standard to C++20 as requested
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add QuickJS-NG subdirectory
add_subdirectory(third_party/quickjs)

# Source files for the runtime engine
set(ENGINE_SOURCES
    src/runtime/Runtime.cpp
    src/runtime/Runtime.h
    src/runtime/Executor.cpp
    src/runtime/Executor.h
    src/console/Console.cpp
    src/console/Console.h
    src/utils/FileUtils.cpp
    src/utils/FileUtils.h
    src/utils/Formatter.cpp
    src/utils/Formatter.h
)

# 1. Main JavaScript Runtime Executable
add_executable(js_runtime 
    src/main.cpp 
    ${ENGINE_SOURCES}
)

# Link against the QuickJS-NG library target ('qjs')
target_link_libraries(js_runtime PRIVATE qjs)

# Set compile options/warnings
if(MSVC)
    target_compile_options(js_runtime PRIVATE /W4)
else()
    target_compile_options(js_runtime PRIVATE -Wall -Wextra)
endif()

# 2. C++ Runtime Tests Executable
add_executable(js_runtime_tests 
    tests/RuntimeTests.cpp
    ${ENGINE_SOURCES}
)
target_link_libraries(js_runtime_tests PRIVATE qjs)

# 3. Example JS Integration Tests Executable
add_executable(js_runtime_example_tests 
    tests/ExampleTests.cpp
    ${ENGINE_SOURCES}
)
target_link_libraries(js_runtime_example_tests PRIVATE qjs)
