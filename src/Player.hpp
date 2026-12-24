#pragma once

#include <utility>

#include <SFML/Graphics.hpp>
#include "MovementComponent.hpp"
#include "HitboxComponent.hpp"
#include "HealthComponent.hpp"
#include "Item.hpp"
#include "StatsComponent.hpp"

class Player
{
    private:
        sf::Sprite sprite;
        sf::Vector2f position;

        MovementComponent movement;
        HitboxComponent hitbox{{9,8}, {4,24}};
        HealthComponent health{30};

        Item equippedWeapon{};
        Item equippedArmor{};
        Item equippedAccessory{};

        StatsComponent stats{};
    public:
        Player(sf::Texture& texture) : sprite(texture) {}

        void update(float dt, World& world)
        {
            movement.update(position, dt, hitbox, world);
            sprite.setPosition(position);
        }
        void draw(sf::RenderWindow& window)
        {
            window.draw(sprite);
        }

        sf::Sprite& getSprite() { return sprite; }
        HealthComponent& getHealthComponent() { return health; }
        sf::Vector2f getHitboxCenter()
        {
            auto bounds = hitbox.getBounds(position);
            return {bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f};
        }
        void setPosition(sf::Vector2f pos) { position = pos; sprite.setPosition(position); }

        void equipItem(Item item)
        {
            switch (item.type)
            {
                case ItemType::Weapon:
                    equipWeapon(std::move(item));
                    break;
                case ItemType::Armor:
                    equippedArmor = std::move(item);
                    break;
                case ItemType::Accessory:
                    equippedAccessory = std::move(item);
                    break;
                case ItemType::Normal:
                case ItemType::Consumable:
                    break;
            }
        }

        void equipWeapon(Item item)
        {
            if (item.type != ItemType::Weapon)
                return;

            equippedWeapon = std::move(item);
        }
        void unequipWeapon() { equippedWeapon = Item{}; }

        Item& getEquippedWeapon() { return equippedWeapon; }
        Item& getEquippedArmor() { return equippedArmor; }
        Item& getEquippedAccessory() { return equippedAccessory; }
        int getWeaponAttackBonus() { return equippedWeapon.attackBonus; }

        void setStats(int attack, int defense, int magic, int speed)
        {
            stats.attack = attack;
            stats.defense = defense;
            stats.magic = magic;
            stats.speed = speed;
        }
        int getAttack() { return stats.attack; }
        int getDefense() { return stats.defense; }
        int getMagic() { return stats.magic; }
        int getSpeed() { return stats.speed; }
};
