/**
 * @file game/entity/player.hpp
 */

#pragma once

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

#include "game/entity/entity_data.hpp"

/**
 * @namespace game::entity
 * @brief 实体相关数据。
 */
namespace game::entity {

/**
 * @class Player
 * @brief 玩家类。
 */
class Player
{
private:
    EntityData m_data;   ///< 玩家实体属性数据。
    sf::Sprite m_sprite; ///< 玩家贴图精灵。

public:
    /**
     * @brief 构造玩家。
     * @param data 玩家实体属性数据。
     */
    explicit Player(EntityData data);

public:
    /**
     * @brief 获取玩家实体属性数据。
     * @return 玩家实体属性数据的只读引用。
     */
    [[nodiscard]] auto data() const -> const EntityData&;

    /**
     * @brief 获取玩家贴图。
     * @return 玩家贴图的只读引用。
     */
    [[nodiscard]] auto texture() const -> const sf::Texture&;

    /**
     * @brief 获取玩家贴图精灵。
     * @return 玩家贴图精灵的只读引用。
     */
    [[nodiscard]] auto sprite() const -> const sf::Sprite&;

    /**
     * @brief 使用 WASD 移动。
     * @param delta_time 与上一帧的时间间隔，单位为秒。
     */
    void move(float delta_time);

    /**
     * @brief 攻击。
     */
    void attack();

};

/**
 * @brief 创建玩家实体属性数据。
 * @return 玩家实体属性数据。
 */
[[nodiscard]] auto create_player_data() -> EntityData;

}
