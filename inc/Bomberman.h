/**
 * @file Bomberman.h
 * @brief Declaration of the Bomberman class
 */

#pragma once

#include "StateStack.h"

namespace bb
{
   /**
    * @class Bomberman
    * @brief Class representing the main game object.
    */
   class Bomberman
   {
   public:
      Bomberman();

      void run();
      void draw();
      void events();
      void update();

   private:
      StateStack m_state_stack;
   };
}
