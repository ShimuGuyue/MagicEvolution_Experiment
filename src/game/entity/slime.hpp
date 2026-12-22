/**
 * @file game/entity/slime.hpp
 */

#pragma once

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>

#include "game/entity/entity_data.hpp"

/**
 * @namespace game::entity
 * @brief 实体相关数据。
 */
namespace game::entity {

/**
 * @class Slime
 * @brief 史莱姆类。
 */
class Slime
{
private:
    EntityData m_data;   ///< 史莱姆实体属性数据。
    sf::Sprite m_sprite; ///< 史莱姆贴图精灵。

public:
    /**
     * @brief 构造史莱姆。
     * @param data 史莱姆实体属性数据。
     */
    explicit Slime(EntityData data);

public:
    /**
     * @brief 获取史莱姆实体属性数据。
     * @return 史莱姆实体属性数据的只读引用。
     */
    [[nodiscard]] auto data() const -> const EntityData&;

    /**
     * @brief 获取史莱姆贴图。
     * @return 史莱姆贴图的只读引用。
     */
    [[nodiscard]] auto texture() const -> const sf::Texture&;

    /**
     * @brief 获取史莱姆贴图精灵。
     * @return 史莱姆贴图精灵的只读引用。
     */
    [[nodiscard]] auto sprite() const -> const sf::Sprite&;

    /**
     * @brief 向目标位置直线移动。
     * @param delta_time 与上一帧的时间间隔，单位为秒。
     * @param target_position 目标位置。
     */
    void move(float delta_time, const sf::Vector2f& target_position);

};

/**
 * @brief 创建史莱姆实体属性数据。
 * @param position 史莱姆初始位置。
 * @return 史莱姆实体属性数据。
 */
[[nodiscard]] auto create_slime_data(sf::Vector2f position) -> EntityData;

}
