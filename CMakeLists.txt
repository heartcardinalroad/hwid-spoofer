cmake_minimum_required(VERSION 3.20)
project(hwid_spoofer C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT MSVC)
    add_compile_options(-Wall -Wextra -Werror -O2)
else()
    add_compile_options(/W4 /WX)
endif()

add_executable(hwid_spoofer
    src/main.c
    src/spoof.c
    src/reg.c
    src/volume.c
    src/util.c
)
target_compile_definitions(hwid_spoofer PRIVATE _CRT_SECURE_NO_WARNINGS UNICODE _UNICODE)
target_link_libraries(hwid_spoofer PRIVATE advapi32)

option(BUILD_TESTING "Build tests" OFF)
if(BUILD_TESTING)
    enable_testing()
    add_executable(test_util tests/test_util.c src/util.c)
    target_compile_definitions(test_util PRIVATE _CRT_SECURE_NO_WARNINGS)
    add_test(NAME util COMMAND test_util)
endif()
