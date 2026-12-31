cmake_minimum_required(VERSION 3.20)

project(MagicEvolution_Experiment LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 依赖全部由 vcpkg.json 清单提供
find_package(SFML 3 CONFIG REQUIRED COMPONENTS Graphics Window Audio System)
find_package(spdlog CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/application.cpp
    src/conf/conf.cpp
    src/conf/entity/entity_config.cpp
    src/conf/font/ui_font.cpp
    src/conf/spell/spell_config.cpp
    src/conf/texture/entity_texture.cpp
    src/conf/texture/floor_texture.cpp
    src/conf/texture/spell_texture.cpp
    src/debug/command.cpp
    src/game/entity/enemy.cpp
    src/game/entity/player.cpp
    src/game/entity/slime.cpp
    src/game/inventory/inventory.cpp
    src/game/spell/spell.cpp
    src/game/spell/spark.cpp
    src/game/staff/staff.cpp
    src/game/world/background.cpp
    src/page/page.cpp
    src/page/home_page.cpp
    src/page/game_page.cpp
    src/page/test_page.cpp
    src/page/settings_page.cpp
    src/ui/input_box.cpp
    src/ui/inventory_ui.cpp
    src/ui/mouse_cursor.cpp
    src/ui/ui.cpp
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        src
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SFML::Graphics
        SFML::Window
        SFML::Audio
        SFML::System
        spdlog::spdlog
        nlohmann_json::nlohmann_json
)

# 资源随可执行文件分发：运行时按 exe 路径复制 assets/ 目录。
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    COMMENT "复制 assets/ 到可执行文件所在目录"
)

# 交叉编译产物需在干净的 Windows 上直接运行：静态链接 libstdc++/libgcc/libwinpthread
if(MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE -static)
endif()
