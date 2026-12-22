/**
 * @file conf/conf.hpp
 */

#pragma once

#include <filesystem>

/**
 * @namespace conf
 * @brief 配置相关功能。
 */
namespace conf {

/**
 * @brief 初始化可执行文件路径。
 */
void init_executable_path();

/**
 * @brief 获取可执行文件路径。
 * @details 由 init_executable_path() 保证可执行文件路径可用。
 * @return 可执行文件路径的只读引用。
 */
[[nodiscard]] auto executable_path() -> const std::filesystem::path&;

/**
 * @brief 初始化所有静态资源。
 */
void init_all_conf();

}
