cmake_minimum_required(VERSION 3.10.0)
project(Kursovaya VERSION 0.1.0 LANGUAGES C CXX)

add_executable(Kursovaya main.cpp oal.cpp)

target_link_libraries(Kursovaya PRIVATE openal)

add_custom_command(
    TARGET Kursovaya POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/music $<TARGET_FILE_DIR:Kursovaya>/music
)