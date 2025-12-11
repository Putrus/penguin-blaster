/**
 * @file Upgrade.cpp
 * @brief Definicja klasy Upgrade
 */

#include "../inc/Context.h"
#include "../inc/Upgrade.h"

namespace bb
{
   /**
    * @brief Upgrade constructor.
    *
    * Initializes the upgrade based on its type and initial position.
    *
    * @param type The type of the upgrade.
    * @param position The initial position of the upgrade.
    */
   Upgrade::Upgrade(UpgradeType type, const sf::Vector2f& position)
      : m_sprite(Context::get()->resources.getTexture(TextureID::UPGRADES),
         sf::IntRect(0, (int)type * 32, 32, 32), 0.2f, 2, true),
      m_collision_rect(sf::FloatRect(13, 13, 10, 10)), m_type(type)
   {
      m_sprite.setPosition(position);
   }

   /**
    * @brief Draws the upgrade.
    *
    * Implementation of sf::Drawable. Draws the upgrade on screen.
    *
    * @param target The sf::RenderTarget to draw the upgrade on.
    * @param states Additional render states (optional).
    */
   void Upgrade::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   /**
    * @brief Updates the upgrade state.
    *
    * Implementation from Updatable. Updates the upgrade based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void Upgrade::update(float dt)
   {
      m_time += dt;
      if (m_time > 2.f)
      {
         m_time = 0.f;
         m_destructible = true;
      }

      m_sprite.update(dt);
   }

   /**
    * @brief Returns the upgrade collision rectangle.
    *
    * Implementation from Collisionable. Returns the collision rectangle for the upgrade.
    *
    * @return The collision rectangle of the upgrade.
    */
   sf::FloatRect Upgrade::getCollisionRect() const
   {
      sf::FloatRect real_collision_rect = m_collision_rect;
      real_collision_rect.left += m_sprite.getPosition().x;
      real_collision_rect.top += m_sprite.getPosition().y;
      return real_collision_rect;
   }

   /**
    * @brief Returns the upgrade type.
    *
    * @return The type of the upgrade.
    */
   UpgradeType Upgrade::getType() const
   {
      return m_type;
   }

   /**
    * @brief Checks whether the upgrade is destructible.
    *
    * @return true if the upgrade is destructible, false otherwise.
    */
   bool Upgrade::isDestructible() const
   {
      return m_destructible;
   }
}