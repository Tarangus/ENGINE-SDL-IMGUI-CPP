cmake_minimum_required(VERSION 3.25.1)
project(sdl_starter)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# option(ENABLE_EDITOR "Build the editor tools" ON)

# if(ENABLE_EDITOR)
#     target_compile_definitions(Engine PRIVATE ENABLE_EDITOR)
#     target_sources(Engine PRIVATE src/Editor/EditorUI.cpp)
#     target_sources(Engine PRIVATE src/editor/EditorSystem.cpp)
#     target_link_libraries(Engine PRIVATE imgui)
# endif()

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/core/App.cpp
    src/scene/Scene.cpp
    src/Editor/EditorUI.cpp
    src/editor/EditorSystem.cpp
    vendored/imgui/imgui.cpp
    vendored/imgui/imgui_draw.cpp
    vendored/imgui/imgui_demo.cpp
    vendored/imgui/imgui_impl_sdl3.cpp
    vendored/imgui/imgui_impl_sdlrenderer3.cpp
    vendored/imgui/imgui_tables.cpp
    vendored/imgui/imgui_widgets.cpp

)


# Подключаем только заголовки SDL3 и ImGui без пересборки самой SDL3
target_include_directories(${PROJECT_NAME} PRIVATE
    src
    vendored/SDL/include
    vendored/imgui
    vendored/entt
)

# Линкуем напрямую с готовой SDL3.dll (MinGW умеет линковаться прямо к .dll!)
target_link_libraries(${PROJECT_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/SDL3.dll"
)
set(SDL_ASSEMBLY OFF CACHE BOOL "" FORCE)
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# Автоматически копируем SDL3.dll в папку build при сборке
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_SOURCE_DIR}/SDL3.dll"
    $<TARGET_FILE_DIR:${PROJECT_NAME}>
)
