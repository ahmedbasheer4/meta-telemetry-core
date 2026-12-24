cmake_minimum_required(VERSION 3.16)
project(sys-gpio-latch LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTING "Build host-side unit tests" OFF)

# Hardware-agnostic state machine library (shared by app and unit tests)
add_library(state_machine STATIC src/state_machine.cpp)
target_include_directories(state_machine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(state_machine PRIVATE -Wall -Wextra -Wpedantic)

if(BUILD_TESTING)
    enable_testing()
    add_executable(test_state_machine tests/test_state_machine.cpp)
    target_link_libraries(test_state_machine PRIVATE state_machine)
    add_test(NAME state_machine_tests COMMAND test_state_machine)
endif()

# Main embedded target executable (requires libgpiod v2)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD REQUIRED libgpiod>=2.0)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/gpio_latch_guard.cpp
    src/gpio_button_input.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE ${GPIOD_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE state_machine ${GPIOD_LIBRARIES})
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)