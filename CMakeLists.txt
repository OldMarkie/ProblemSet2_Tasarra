cmake_minimum_required(VERSION 3.16)

project("ProblemSet2_Tasarra" LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(ProblemSet2_Tasarra
    ProblemSet2_Tasarra.cpp
    ProblemSet2_Tasarra.h
 "MainWindow.h" "MainWindow.cpp" "Sensor.h" "Sensor.cpp")

target_link_libraries(ProblemSet2_Tasarra PRIVATE Qt6::Widgets)

set_property(TARGET ProblemSet2_Tasarra PROPERTY CXX_STANDARD 20)
