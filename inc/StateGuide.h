/**
 * @file StateGuide.h
 * @brief Declaration of the StateGuide class
 */

#pragma once

#include "State.h"

namespace bb
{
   /**
    * @class StateGuide
    * @brief Class representing the game guide (instruction) state.
    *
    * The StateGuide class inherits from the State class and implements behavior for the game guide state,
    * which may contain instructions, hints, etc.
    */
   class StateGuide final : public State
   {
   public:
      StateGuide(StateStack* stack);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;

   private:
      void backToMenu();

      sf::Text m_text;
   };
}
