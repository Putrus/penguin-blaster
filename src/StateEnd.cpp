/**
 * @file StateEnd.cpp
 * @brief Definition of the StateEnd class
 */

#include "../inc/StateEnd.h"

namespace bb
{
   /**
    * @brief StateEnd constructor.
    *
    * Initializes the end-game state object, taking a pointer to the state stack and the id
    * of the player who won the game.
    *
    * @param stack Pointer to the StateStack to which the end state will belong.
    * @param win_player_id Identifier of the player who won the game.
    */
   StateEnd::StateEnd(StateStack* stack, int win_player_id)
      : State(stack)
   {
      // set the displayed text position
      m_text.setFont(Context::get()->resources.getFont(FontID::PIXEL));
      m_text.setPosition(16.f, 50.f);
      m_text.setString("THE GAME HAS ENDED.\n\nPLAYER " + std::to_string(win_player_id) + " WON!\n\nESCAPE : BACK TO MENU");
      
      // choose color depending on which player won
      if (win_player_id == 0)
      {
         m_text.setFillColor(sf::Color::Yellow);
      }
      else if (win_player_id == 1)
      {
         m_text.setFillColor(sf::Color::Blue);
      }
      else if (win_player_id == 2)
      {
         m_text.setFillColor(sf::Color::Green);
      }
      else
      {
         m_text.setFillColor(sf::Color::Red);
      }
   }

   /**
    * @brief Draws the end-game state.
    *
    * State implementation. Draws the end-game state to the screen.
    *
    * @param target The sf::RenderTarget where the end state will be drawn.
    * @param states Additional render states (optional).
    */
   void StateEnd::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_text);
   }

   /**
    * @brief Handles SFML events in the end-game state.
    *
    * State implementation. Handles SFML events such as keyboard and mouse input.
    *
    * @param event The SFML event to handle.
    */
   void StateEnd::event(const sf::Event& event)
   {
      if (event.type == sf::Event::KeyReleased)
      {
         switch (event.key.code)
         {
         case sf::Keyboard::Escape:
            backToMenu();
            break;
         }
      }
   }

   /**
    * @brief Updates the end-game state.
    *
    * State implementation. Updates the end-game state based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateEnd::update(float dt)
   {
   }

   /**
    * @brief Returns to the menu.
    *
    * Switches the game state to MENU, allowing a return to the main menu.
    */
   void StateEnd::backToMenu()
   {
      // returning to menu is done by popping the current state off the stack, as the menu remains on the stack
      popState();
   }
}