cmake_minimum_required(VERSION 4.0)
project(Sudoku_Project_Final_Final)


set(SFML_ROOT C:SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit.zip)


find_package(SFML 3 REQUIRED system window graphics network audio) # Specify required components


if (SFML_FOUND)
    include_directories(${SFML_INCLUDE_DIR})
endif()

add_executable(Sudoku_Project_Final_Final main.cpp
        Sudoku_game.cpp
        Window.cpp)


target_link_libraries(YourExecutableName ${SFML_LIBRARIES})

set(CMAKE_CXX_STANDARD 20)



