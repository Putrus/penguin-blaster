/**
 * @file AnimatedSprite.cpp
 * @brief Definition of the AnimatedSprite class
 */

#include "../inc/AnimatedSprite.h"

namespace bb
{
   /**
   * @brief Constructor of the AnimatedSprite class.
   *
   * Initializes an animated sprite object based on a texture, a frame rectangle, frame duration,
   * number of frames, and a flag indicating whether the animation should loop infinitely.
   *
   * @param texture The texture to use for the sprite.
   * @param frame The rectangle of the animation frame on the texture.
   * @param time_per_frame Duration of a single frame (in seconds).
   * @param frames Number of frames in the animation.
   * @param infinite Flag indicating whether the animation should be infinite.
   */
   AnimatedSprite::AnimatedSprite(const sf::Texture& texture,
      const sf::IntRect& frame, float time_per_frame,
      int frames, bool infinite/* = true*/)
      : m_time_per_frame(time_per_frame), m_frames(frames), m_infinite(infinite)
   {
      m_sprite.setTexture(texture);
      m_sprite.setTextureRect(frame);
   }

   /**
   * @brief Draws the animated sprite.
   *
   * Implementation of the base class sf::Drawable. Renders the animated sprite object on the screen.
   *
   * @param target The sf::RenderTarget object where the animated sprite should be drawn.
   * @param states Additional render states (optional).
   */
   void AnimatedSprite::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   /**
   * @brief Updates the animated sprite.
   *
   * Implementation of the base class Updatable. Updates the animation based on the elapsed time.
   *
   * @param dt Time (in seconds) elapsed since the last update.
   */
   void AnimatedSprite::update(float dt)
   {
      sf::IntRect frame = m_sprite.getTextureRect();
      m_time += dt;
      while (m_time >= m_time_per_frame)
      {
         m_time -= m_time_per_frame;
         frame.left = frame.left + frame.width;
         if (frame.left == frame.width * m_frames)
         {
            if (m_infinite)
            {
               frame.left = 0;
            }
            else
            {
               m_ended = true;
               return;
            }
         }
         m_sprite.setTextureRect(frame);
      }
   }

   /**
   * @brief Checks if the animation has ended.
   *
   * @return true if the animation has ended, false otherwise.
   */
   bool AnimatedSprite::hasEnded() const
   {
      return m_ended;
   }

   /**
   * @brief Sets the position of the animated sprite.
   *
   * @param position The new position of the animated sprite.
   */
   void AnimatedSprite::setPosition(const sf::Vector2f& position)
   {
      m_sprite.setPosition(position);
   }

   /**
   * @brief Gets the current position of the animated sprite.
   *
   * @return The current position of the animated sprite.
   */
   sf::Vector2f AnimatedSprite::getPosition() const
   {
      return m_sprite.getPosition();
   }


   /**
   * @brief Gets the current animation frame.
   *
   * @return The index of the current animation frame.
   */
   int AnimatedSprite::getFrame() const
   {
      
      return m_sprite.getTextureRect().left / m_sprite.getTextureRect().width;
   }
}