/**
 * @file MenuItem.h
 * @brief Declaration of the MenuItem class
 */

#pragma once

#include <SFML/Graphics.hpp>

namespace bb
{
   /**
    * @class MenuItem
    * @brief Class representing a menu item.
    *
    * The MenuItem class inherits from sf::Drawable, implementing a menu item that can be drawn.
    */
   class MenuItem : public sf::Drawable
   {
   public:
      MenuItem(const sf::Vector2f& position,
         const std::string& text, const sf::Font& font);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

      void deselect();
      void select();

      bool isSelected() const;

      std::string getText() const;

   private:
      sf::Text m_text;
      bool m_selected = false;
   };
}
