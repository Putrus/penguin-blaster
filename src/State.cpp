/**
 * @file State.cpp
 * @brief Definition of the State class
 */

#include "../inc/State.h"
#include "../inc/StateStack.h"

namespace bb
{
   /**
    * @brief State constructor.
    *
    * Initializes the game state object, assigning it a pointer to the state stack.
    *
    * @param stack Pointer to the StateStack to which this state will belong.
    */
   State::State(StateStack* stack) : m_stack(stack)
   {
      if (m_stack == nullptr)
      {
         throw std::runtime_error("State::State Stack is nullptr");
      }
   }

   /**
    * @brief Removes the current state from the stack.
    *
    * Removes the current state from the game state stack.
    */
   void State::popState()
   {
      m_stack->popState();
   }

   /**
    * @brief Pushes a new state onto the stack.
    *
    * Adds a new state to the game state stack.
    *
    * @param id Identifier of the new state.
    * @param param Optional parameter that can be passed to the new state.
    */
   void State::pushState(StateID id, int param/* = 0*/)
   {
      m_stack->pushState(id, param);
   }
}