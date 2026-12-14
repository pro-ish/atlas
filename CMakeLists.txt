cmake_minimum_required(VERSION 3.16)
project(ATLAS LANGUAGES CXX)

find_package(Threads REQUIRED)

add_executable(atlas src/main.cpp)
target_include_directories(atlas PRIVATE include)
target_compile_features(atlas PRIVATE cxx_std_17)
target_link_libraries(atlas PRIVATE Threads::Threads)

enable_testing()
add_executable(kinematics_test tests/kinematics_test.cpp)
target_include_directories(kinematics_test PRIVATE include)
target_compile_features(kinematics_test PRIVATE cxx_std_17)
add_test(NAME kinematics COMMAND kinematics_test)