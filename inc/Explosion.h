/**
 * @file Explosion.h
 * @brief Declaration of the Explosion class
 */

#pragma once

#include "Bomb.h"
#include "Collisionable.h"

namespace bb
{
   /**
    * @class Explosion
    * @brief Class representing an explosion in the game.
    *
    * The Explosion class inherits from Collisionable, sf::Drawable, and Updatable,
    * implementing an explosion effect that can be drawn, updated, and used for collision detection.
    */
   class Explosion final : public Collisionable, public sf::Drawable, public Updatable
   {
   public:
      Explosion(BombType type, const sf::Vector2f& position);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void update(float dt) override;

      sf::FloatRect getCollisionRect() const override;

      bool hasEnded() const;

   private:
      AnimatedSprite m_sprite;
      sf::FloatRect m_collision_rect;
   };
}
