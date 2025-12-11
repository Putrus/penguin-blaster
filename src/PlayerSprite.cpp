/**
 * @file PlayerSprite.cpp
 * @brief Definition of the PlayerSprite class
 */

#include "../inc/Context.h"
#include "../inc/PlayerSprite.h"

namespace bb
{
   /**
    * @brief PlayerSprite constructor.
    *
    * Initializes the player sprite based on its identifier and starting position.
    *
    * @param id Player identifier.
    * @param position Player starting position.
    */
   PlayerSprite::PlayerSprite(int id, const sf::Vector2f& position)
   {
      if (id < 0 || id > 3)
      {
         throw std::runtime_error("PlayerSprite::PlayerSprite Wrong player id. Failed to create sprite");
      }

      // set the specific texture depending on the player id
      switch (id)
      {
      case 0:
         m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::PENGUIN0));
         break;
      case 1:
         m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::PENGUIN1));
         break;
      case 2:
         m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::PENGUIN2));
         break;
      case 3:
         m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::PENGUIN3));
         break;
      default:
         throw std::runtime_error("Player::Player Wrong player id. Failed to create player");
         break;
      }

      m_sprite.setPosition(position);
      m_sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
   }

   /**
    * @brief Draws the player sprite.
    *
    * sf::Drawable implementation. Draws the player sprite to the screen.
    *
    * @param target The sf::RenderTarget where the player sprite will be drawn.
    * @param states Additional render states (optional).
    */
   void PlayerSprite::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   /**
    * @brief Updates the player sprite state.
    *
    * Updatable implementation. Updates the player sprite based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void PlayerSprite::update(float dt)
   {
      // if the player is dead, do not update the sprite
      if (m_dead)
      {
         return;
      }

      //aktualizacja czasu
      m_time += dt;

      //aktualna animacja i klatka animacji
      int current_animation = m_sprite.getTextureRect().top / m_sprite.getTextureRect().height;
      int current_frame = m_sprite.getTextureRect().left / m_sprite.getTextureRect().width;
      if (current_animation <= 3) //animacja idle
      {
         while (m_time >= m_idle_time_per_frame)
         {
            m_time -= m_idle_time_per_frame;
            current_frame = (current_frame + 1) % m_frames;
            if (current_frame == 2)
            {
               int random_number = std::rand() % 100;
               // 15% chance to blink
               if (random_number <= 85)
               {
                  current_frame = 0;
               }
            }
         }
      }
      else if (current_animation <= 7) //animacja run
      {
         while (m_time >= m_run_time_per_frame)
         {
            m_time -= m_run_time_per_frame;
            current_frame = (current_frame + 1) % m_frames;
         }
      }
      else //animacja umierania
      {
         while (m_time >= m_idle_time_per_frame)
         {
            m_time -= m_idle_time_per_frame;
            current_frame = (current_frame + 1);
            if (current_frame == m_frames)
            {
               // if the death animation finished then the player is dead
               m_dead = true;
               return;
            }
         }
      }

      // update texture rectangle
      sf::IntRect new_texture_rect = sf::IntRect(
         current_frame * m_sprite.getTextureRect().width,
         current_animation * m_sprite.getTextureRect().height,
         m_sprite.getTextureRect().width, m_sprite.getTextureRect().height);
      m_sprite.setTextureRect(new_texture_rect);
   }

   /**
    * @brief Checks whether the player is dying.
    *
    * @return true if the player is dying, false otherwise.
    */
   bool PlayerSprite::isDying() const
   {
      return getAnimation() == PlayerAnimation::DEAD;
   }

   /**
    * @brief Checks whether the player is dead.
    *
    * @return true if the player is dead, false otherwise.
    */
   bool PlayerSprite::isDead() const
   {
      return m_dead;
   }

   /**
    * @brief Returns the current animation of the player sprite.
    *
    * @return The current player sprite animation.
    */
   PlayerAnimation PlayerSprite::getAnimation() const
   {
      return (PlayerAnimation)(m_sprite.getTextureRect().top / m_sprite.getTextureRect().height);
   }

   /**
    * @brief Sets the player sprite animation.
    *
    * @param animation The new player sprite animation.
    */
   void PlayerSprite::setAnimation(PlayerAnimation animation)
   {
      int current_animation = m_sprite.getTextureRect().top / m_sprite.getTextureRect().height;
      if ((int)animation == current_animation)
      {
         return;
      }

      sf::IntRect new_texture_rect = sf::IntRect(0,
         (int)animation * m_sprite.getTextureRect().height,
         m_sprite.getTextureRect().width, m_sprite.getTextureRect().height);
      m_sprite.setTextureRect(new_texture_rect);
   }

   /**
    * @brief Returns the player sprite position.
    *
    * @return The player sprite position.
    */
   sf::Vector2f PlayerSprite::getPosition() const
   {
      return m_sprite.getPosition();
   }

   /**
    * @brief Sets the player sprite position.
    *
    * @param position The new player sprite position.
    */
   void PlayerSprite::setPosition(const sf::Vector2f& position)
   {
      m_sprite.setPosition(position);
   }

   /**
    * @brief Returns the run animation frame duration for the player.
    *
    * @return The run frame duration.
    */
   float PlayerSprite::getRunTimePerFrame() const
   {
      return m_run_time_per_frame;
   }

   /**
    * @brief Sets the run animation frame duration for the player.
    *
    * @param run_time_per_frame The new run frame duration.
    */
   void PlayerSprite::setRunTimePerFrame(float run_time_per_frame)
   {
      if (m_run_time_per_frame > 0.016f)
      {
         m_run_time_per_frame = run_time_per_frame;
      }
   }

}