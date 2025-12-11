/**
 * @file Context.cpp
 * @brief Definition of the Context class
 */

#include "../inc/Context.h"

namespace bb
{
   // initialize the static pointer to the Context object
   Context* Context::context = nullptr;

   /**
    * @brief Context constructor.
    *
    * Initializes the context object, creating a window with given parameters
    * and setting the game's frame duration.
    *
    * @param video_mode Video mode for the game window.
    * @param window_name The game window title.
    * @param time_per_frame The duration of a single game frame.
    */
   Context::Context(const sf::VideoMode video_mode,
      const std::string& window_name, const sf::Time& time_per_frame)
      : window(video_mode, window_name), time_per_frame(time_per_frame)
   {
      window.setFramerateLimit(0);
      window.setVerticalSyncEnabled(true);
   }

   /**
    * @brief Returns the pointer to the Context object.
    *
    * Creates the Context object if it does not exist yet and returns its pointer.
    *
    * @return Pointer to the Context object.
    */
   Context* Context::get()
   {
      if (context == nullptr)
      {
         context = new Context(sf::VideoMode(480, 480), "Bomberman", sf::milliseconds(16));
      }
      return context;
   }
}