cmake_minimum_required(VERSION 3.14)
project(post_silicon_bringup VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bringup_core
    src/core/register_map.cpp
    src/core/test_runner.cpp
    src/buses/i2c_bus.cpp
    src/buses/spi_bus.cpp
    src/buses/jtag_adapter.cpp
    src/subsystems/pcie_gen3.cpp
    src/subsystems/ddr4_controller.cpp
    src/subsystems/memory_verifier.cpp
    src/factories/device_factory.cpp
)

target_include_directories(bringup_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(bringup_demo src/main.cpp)
target_link_libraries(bringup_demo PRIVATE bringup_core)

enable_testing()
add_executable(bringup_unit_tests tests/unit_tests.cpp)
target_link_libraries(bringup_unit_tests PRIVATE bringup_core)
add_test(NAME unit_tests COMMAND bringup_unit_tests)
