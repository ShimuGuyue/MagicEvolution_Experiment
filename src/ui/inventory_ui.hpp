/**
 * @file ui/inventory_ui.hpp
 */

#pragma once

#include <cstdint>

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/Vector2.hpp>

/**
 * @namespace ui
 * @brief 界面相关类。
 */
namespace ui {

/**
 * @brief 初始化背包界面资源。
 */
void init_inventory_ui();

/**
 * @class InventoryUI
 * @brief 背包界面。
 * @details 绘制法杖、道具与法术三组槽位。
 */
class InventoryUI
{
public:
    /**
     * @brief 渲染背包界面。
     * @param target 渲染目标。
     * @param offset 游戏画面在渲染目标中的偏移。
     * @param scale 基础像素到渲染目标像素的缩放倍数。
     */
    void render(sf::RenderTarget& target, sf::Vector2u offset, std::uint32_t scale) const;

};

}
