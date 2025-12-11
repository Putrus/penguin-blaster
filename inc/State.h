/**
 * @file State.h
 * @brief Declaration of the State class and the StateID enum
 */

#pragma once

#include "Context.h"
#include "Eventable.h"
#include "Updatable.h"

namespace bb
{
   class StateStack;

   /**
    * @enum StateID
    * @brief Enumeration of game state identifiers.
    *
    * Defines identifiers for different game states, such as MENU, GAME, GUIDE, etc.
    */
   enum class StateID : int
   {
      NONE = 0,
      MENU,
      GAME,
      GUIDE,
      END
   };

   /**
    * @class State
    * @brief Abstract class representing a game state.
    *
    * The State class defines the interface for different game states. It inherits from sf::Drawable,
    * Eventable, and Updatable, meaning it can be drawn, handle SFML events, and update its state in real time.
    */
   class State : public sf::Drawable, public Eventable, public Updatable
   {
   public:
      State(StateStack* stack);

      // draw
      // event
      // update

   protected:
      void popState();
      void pushState(StateID id, int param = 0);

   private:
      StateStack* m_stack;
   };
}
