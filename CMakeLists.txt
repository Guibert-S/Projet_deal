cmake_minimum_required(VERSION 3.27)
project(untitled1)

set(CMAKE_CXX_STANDARD 17)

# Include directories for MySQL Connector/C++
include_directories(D:/ProgramFiles/MySQL/mysql-connector-c++-8.4.0-winx64/include)

# Modifier le chemin vers le répertoire qui contient les fichiers de bibliothèque pour MinGW
link_directories(D:/ProgramFiles/MySQL/mysql-connector-c++-8.4.0-winx64/lib64)

# Création de l'exécutable
add_executable(untitled1 main.cpp DatabaseManager.cpp)

target_link_libraries(untitled1 mysqlcppconn)
