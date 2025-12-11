/**
 * @file Eventable.h
 * @brief Declaration of the Eventable interface
 */

#pragma once

#include <SFML/Graphics.hpp>

namespace bb
{
   /**
    * @class Eventable
    * @brief Interface for classes handling SFML events.
    *
    * Abstract class defining the interface for classes that handle SFML events.
    * A derived class should implement the event function to respond to SFML events.
    */
   class Eventable
   {
   public:
      /**
       * @brief Handles SFML events.
       *
       * Abstract function that must be implemented by derived classes.
       * Handles SFML events such as key presses, mouse movement, etc.
       *
       * @param event The SFML event to handle.
       */
      virtual void event(const sf::Event& event) = 0;
   };
}
