cmake_minimum_required(VERSION 3.16)

project(BackupProjekt)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(AWSSDK REQUIRED COMPONENTS s3)

#Eigenes Programm
add_executable(backup
    src/main.cpp
    src/BackupManager.cpp
)

target_include_directories(backup PRIVATE src)

target_link_libraries(backup
    ${AWSSDK_LINK_LIBRARIES}
)