
cmake_minimum_required(VERSION 3.20)

project(ThermalImage VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Image Enhancement Application
# Image Enhancement Application
add_executable(ThermalImage
    src/main.cpp
    src/ImageEnhancement.cpp
)

target_include_directories(ThermalImage PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    ${PROJECT_SOURCE_DIR}/include
)
target_link_libraries(ThermalImage PRIVATE ${OpenCV_LIBS})

# Motion Detection Application
add_executable(MotionDetection src/MotionDetection.cpp)

target_include_directories(MotionDetection PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(MotionDetection PRIVATE ${OpenCV_LIBS})

# Google Test
enable_testing()

find_package(GTest CONFIG REQUIRED)

add_executable(ThermalImageTests
    tests/ThermalImageTests.cpp
    src/ImageEnhancement.cpp
)

target_include_directories(ThermalImageTests PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(ThermalImageTests
    PRIVATE
    GTest::gtest_main
    ${OpenCV_LIBS}
)

include(GoogleTest)
gtest_discover_tests(ThermalImageTests)
