/**
 * @file main.cpp
 * @brief Main entry point
 */

#include "../inc/Bomberman.h"

#include <fstream>

/**
 * @brief Main function that runs the game
 *
 * @note The argv parameters are not used
 *
 * @warning Game error information is written to the file error.txt
 */
int main(int argc, char** argv)
{
   try
   {
      // start the Bomberman game
      bb::Bomberman bomberman;
      bomberman.run();
   }
   catch (const std::exception& e)
   {
      // if any exception occurs, write information to error.txt
      std::ofstream error_file("error.txt");
      error_file << e.what();
   }
   return 0;
}