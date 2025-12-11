/**
 * @file Bomberman.cpp
 * @brief Definition of the Bomberman class
 */

#include "../inc/Bomberman.h"

namespace bb
{
   /**
    * @brief Bomberman constructor.
    *
    * Initializes the Bomberman object, setting the initial game state to MENU.
    */
   Bomberman::Bomberman() : m_state_stack(StateID::MENU)
   {
   }

   /**
    * @brief Runs the main game loop.
    *
    * Responsible for handling events, updating game logic and drawing frames.
    */
   void Bomberman::run()
   {
      sf::Clock clock;
      sf::Time time = sf::Time::Zero;
      while (Context::get()->window.isOpen())
      {
         events(); // handle input events (keyboard, etc.)
         time += clock.restart();
         while (time >= Context::get()->time_per_frame)
         {
            time -= Context::get()->time_per_frame;
            update(); // update game each time_per_frame
         }
         draw(); // draw game
      }
   }

   /**
    * @brief Draws the current game state.
    *
    * Clears the window, draws the current state stack and displays the frame.
    */
   void Bomberman::draw()
   {
      Context::get()->window.clear();
      Context::get()->window.draw(m_state_stack);
      Context::get()->window.display();
   }

   /**
    * @brief Handles input events.
    *
    * Checks events such as window closing and forwards events to the state stack.
    */
   void Bomberman::events()
   {
      sf::Event event;
      while (Context::get()->window.pollEvent(event))
      {
         if (event.type == sf::Event::Closed)
         {
            Context::get()->window.close();
         }

         m_state_stack.event(event);
      }
   }

   /**
    * @brief Updates the game logic.
    *
    * Updates the state stack based on elapsed time.
    */
   void Bomberman::update()
   {
      m_state_stack.update(Context::get()->time_per_frame.asSeconds());
   }
}