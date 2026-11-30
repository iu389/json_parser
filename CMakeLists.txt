cmake_minimum_required(VERSION 3.16)

project(json_parser LANGUAGES CXX)

add_executable(json_parser
    src/main.cpp
    src/Lexer.cpp
    src/Parser.cpp
    src/FileReader.cpp
)

target_include_directories(json_parser PRIVATE include)

set_target_properties(json_parser PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
