cmake_minimum_required(VERSION 3.15)
project(lab2 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(main
  src/main.cpp
  src/assets/Note/Note.cpp
  src/assets/StandardStreams/StandardStreams.cpp
  src/assets/FileStreams/FileStreams.cpp
)

