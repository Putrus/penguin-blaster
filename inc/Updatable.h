/**
 * @file Updatable.h
 * @brief Declaration of the Updatable interface
 */

#pragma once

namespace bb
{
   /**
    * @class Updatable
    * @brief Interface for classes that require real-time logic updates.
    *
    * Abstract class defining the interface for classes that require regular updates of logic
    * in real-time. The inheriting class should implement the update function, which updates the object's state.
    */
   class Updatable
   {
   public:
      /**
       * @brief Updates the state of the object.
       *
       * Abstract function that should be implemented by derived classes.
       * Updates the object's state based on the elapsed time dt.
       *
       * @param dt Time (in seconds) that has passed since the last update.
       */
      virtual void update(float dt) = 0;
   };
}
