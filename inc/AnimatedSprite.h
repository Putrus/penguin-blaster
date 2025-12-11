/**
 * @file AnimatedSprite.h
 * @brief Declaration of the AnimatedSprite class
 */

#pragma once

#include "Updatable.h"

#include <SFML/Graphics.hpp>

namespace bb
{
   /**
    * @class AnimatedSprite
    * @brief Class representing an animated sprite.
    *
    * The AnimatedSprite class inherits from sf::Drawable and Updatable,
    * implementing an animated sprite that can be drawn and updated.
    */
   class AnimatedSprite : public sf::Drawable, public Updatable
   {
   public:
      AnimatedSprite(const sf::Texture& texture,
         const sf::IntRect& frame, float time_per_frame,
         int frames, bool infinite = true);
      
      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      virtual void update(float dt) override;

      bool hasEnded() const;

      void setPosition(const sf::Vector2f& position);

      sf::Vector2f getPosition() const;

      int getFrame() const;

   private:
      sf::Sprite m_sprite;
      float m_time = 0.f;
      float m_time_per_frame;
      int m_frames;
      bool m_infinite;
      bool m_ended = false;
   };
}
