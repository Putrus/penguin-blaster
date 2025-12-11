/**
 * @file Bomb.cpp
 * @brief Definition of the Bomb class
 */

#include "../inc/Bomb.h"
#include "../inc/Context.h"

namespace bb
{
   /**
    * @brief Bomb constructor.
    *
    * Initializes a bomb object based on its type, position and the player id.
    *
    * @param type The bomb type.
    * @param position The bomb position.
    * @param player_id Identifier of the player who placed the bomb.
    */
   Bomb::Bomb(BombType type, const sf::Vector2f& position, int player_id)
      : m_type(type), m_sprite(Context::get()->resources.getTexture(TextureID::BOMBS),
         sf::IntRect(0, (int)type * 32, 32, 32), 0.16f, 9, false), m_player_id(player_id)
   {
      m_sprite.setPosition(position);
   }

   /**
    * @brief Draws the bomb.
    *
    * sf::Drawable implementation. Draws the bomb object to the screen.
    *
    * @param target The sf::RenderTarget where the bomb will be drawn.
    * @param states Additional render states (optional).
    */
   void Bomb::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   /**
    * @brief Updates the bomb.
    *
    * Updatable implementation. Updates the bomb state based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void Bomb::update(float dt)
   {
      m_sprite.update(dt);
   }

   /**
    * @brief Checks whether the bomb has exploded.
    *
    * @return true if the bomb has exploded, false otherwise.
    */
   bool Bomb::hasExploded() const
   {
      return m_sprite.hasEnded();
   }

   /**
    * @brief Returns the bomb type.
    *
    * @return The bomb type.
    */
   BombType Bomb::getType() const
   {
      return m_type;
   }

   /**
    * @brief Returns the bomb position.
    *
    * @return The bomb position.
    */
   sf::Vector2f Bomb::getPosition() const
   {
      return m_sprite.getPosition();
   }

   /**
    * @brief Returns the identifier of the player who placed the bomb.
    *
    * @return The player identifier.
    */
   int Bomb::getPlayerId() const
   {
      return m_player_id;
   }
}