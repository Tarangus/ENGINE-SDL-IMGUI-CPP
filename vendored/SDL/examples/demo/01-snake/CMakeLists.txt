cmake_minimum_required(VERSION 3.12)
project(Snake)

# Генерирует compile_commands.json для clangd в Zed
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(app snake.c)
