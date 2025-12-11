#include "../inc/StateGuide.h"

namespace bb
{
   /**
    * @brief StateGuide constructor.
    *
    * Initializes the guide state object, accepting a pointer to the state stack.
    *
    * @param stack Pointer to the StateStack object that will own this guide state.
    */
   StateGuide::StateGuide(StateStack* stack)
      : State(stack)
   {
      // set displayed text
      m_text.setFont(Context::get()->resources.getFont(FontID::PIXEL));
      m_text.setPosition(16.f, 50.f);
      m_text.setString("PLAYER 0 : WSAD + SPACE\n\nPLAYER 1 : ARROWS + ENTER\n\nPLAYER 2 : IJKL + P\n\nPLAYER 3 : 8546 + 0\n\nESCAPE : BACK TO MENU");
   }

   /**
    * @brief Draws the guide state.
    *
    * Implementation from the base State class. Draws the guide state contents.
    *
    * @param target The sf::RenderTarget to draw the guide state on.
    * @param states Additional render states (optional).
    */
   void StateGuide::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_text);
   }

   /**
    * @brief Handles SFML events in the guide state.
    *
    * Implementation from the base State class. Handles SFML events such as
    * keyboard and mouse input.
    *
    * @param event The SFML event to handle.
    */
   void StateGuide::event(const sf::Event& event)
   {
      // handle input; if Escape pressed, return to menu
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
    * @brief Updates the guide state.
    *
    * Implementation from the base State class. Updates the guide state based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateGuide::update(float dt)
   {
   }

   /**
    * @brief Returns to the main menu.
    *
    * Changes the game state to MENU to allow returning to the main menu.
    */
   void StateGuide::backToMenu()
   {
      // returning to the menu means popping the current state off the stack,
      // since the menu remains beneath it on the stack
      popState();
   }
}