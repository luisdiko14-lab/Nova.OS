cmake_minimum_required(VERSION 3.21)
project(NovaShell VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Quick)

qt_add_executable(nova-shell
    src/main.cpp
    src/main.qrc
)

target_link_libraries(nova-shell PRIVATE Qt6::Quick)
install(TARGETS nova-shell RUNTIME DESTINATION bin)
