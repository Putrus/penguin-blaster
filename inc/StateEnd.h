/**
 * @file StateEnd.h
 * @brief Declaration of the StateEnd class
 */

#pragma once

#include "State.h"

namespace bb
{
   /**
    * @class StateEnd
    * @brief Class representing the game end state.
    *
    * The StateEnd class inherits from the State class and implements specific behavior for the game end state.
    * This can include displaying information about the winner and allowing a return to the menu.
    */
   class StateEnd final : public State
   {
   public:
      StateEnd(StateStack* stack, int win_player_id);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;

   private:
      void backToMenu();

      sf::Text m_text;
   };
}
