cmake_minimum_required(VERSION 3.16)
project(stm32_rtos_control_kit LANGUAGES C)

add_library(control_algorithms STATIC
    User/Arithmetic/CRC.c
    User/Arithmetic/PID.c
    User/Arithmetic/slope.c
)
target_include_directories(control_algorithms PUBLIC User/Arithmetic)
target_compile_features(control_algorithms PUBLIC c_std_99)

include(CTest)
if(BUILD_TESTING)
    add_executable(control_algorithms_test tests/control_algorithms_test.c)
    target_link_libraries(control_algorithms_test PRIVATE control_algorithms)
    foreach(module crc pid slope)
        add_test(NAME ${module} COMMAND control_algorithms_test ${module})
    endforeach()
endif()
