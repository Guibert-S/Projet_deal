cmake_minimum_required(VERSION 3.27)
project(untitled1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=c99")


add_executable(connect main.cpp
        DatabaseManager.cpp
        DatabaseManager.h
        Deal.cpp
        Facility.cpp
        Part.cpp
        Portfolio.cpp
        Lender.cpp
        Bank.cpp
        Borrower.cpp)

# Inclut le dossier contenant libpqxx
include_directories("/opt/homebrew/Cellar/libpqxx/7.9.0/include")

target_link_libraries(connect /opt/homebrew/Cellar/libpqxx/7.9.0/lib/libpqxx.dylib)