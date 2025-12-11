/**
 * @file Collisionable.cpp
 * @brief Definition of the Collisionable class
 */

#include "../inc/Collisionable.h"

namespace bb
{
   /**
    * @brief Default constructor for Collisionable.
    */
   Collisionable::Collisionable()
   {
   }

   /**
    * @brief Checks collision with a rectangle.
    *
    * @param rect The rectangle to check collision against.
    * @return true if a collision occurred, false otherwise.
    */
   bool Collisionable::checkCollision(const std::shared_ptr<Collisionable>& other) const
   {
      return getCollisionRect().intersects(other->getCollisionRect());
   }

   /**
    * @brief Returns the object's collision rectangle.
    *
    * Pure virtual function, must be implemented in derived classes.
    *
    * @return The object's collision rectangle.
    */
   bool Collisionable::checkCollision(const sf::FloatRect& rect)
   {
      return getCollisionRect().intersects(rect);
   }
}