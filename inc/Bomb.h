/**
 * @file Bomb.h
 * @brief Declaration of the Bomb class
 */

#pragma once

#include "AnimatedSprite.h"
#include "Updatable.h"

#include <SFML/Graphics.hpp>

namespace bb
{
   /**
    * @enum BombType
    * @brief Types of bombs.
    */
   enum class BombType : int
   {
      Normal = 0,
      Skull,
      Dynamite,
      Holy
   };

   /**
    * @class Bomb
    * @brief Class representing a bomb in the game.
    *
    * The Bomb class inherits from sf::Drawable and Updatable,
    * implementing a bomb that can be drawn and updated.
    */
   class Bomb : public sf::Drawable, public Updatable
   {
   public:
      Bomb(BombType type, const sf::Vector2f& position, int player_id);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void update(float dt) override;

      bool hasExploded() const;

      BombType getType() const;
      sf::Vector2f getPosition() const;

      int getPlayerId() const;

   private:
      AnimatedSprite m_sprite;
      BombType m_type;
      int m_player_id;
   };
}
