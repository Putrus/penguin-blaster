/**
 * @file Collisionable.h
 * @brief Declaration of the Collisionable class
 */

#pragma once

#include "SFML/Graphics.hpp"

namespace bb
{
   /**
    * @class Collisionable
    * @brief Abstract class representing an object capable of collision detection.
    *
    * The Collisionable class allows objects to detect collisions with other objects in the game.
    */
   class Collisionable
   {
   public:
      Collisionable();

      bool checkCollision(const std::shared_ptr<Collisionable>& other) const;
      bool checkCollision(const sf::FloatRect& rect);

      /**
       * @brief Returns the collision rectangle of the object.
       *
       * Pure virtual function, must be implemented in derived classes.
       *
       * @return The collision rectangle of the object.
       */
      virtual sf::FloatRect getCollisionRect() const = 0;
   };
}
