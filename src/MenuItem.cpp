/**
 * @file MenuItem.cpp
 * @brief Definition of the MenuItem class
 */

#include "../inc/MenuItem.h"

namespace bb
{
   /**
    * @brief MenuItem constructor.
    *
    * Initializes a menu item object given position, text and font.
    *
    * @param position The menu item's position on screen.
    * @param text The text displayed on the menu item.
    * @param font The font used to render the text.
    */
   MenuItem::MenuItem(const sf::Vector2f& position,
      const std::string& text, const sf::Font& font)
   {
      m_text.setPosition(position);
      m_text.setString(text);
      m_text.setFont(font);
      m_text.setFillColor(sf::Color::White);
   }

   /**
    * @brief Draws the menu item.
    *
    * sf::Drawable implementation. Draws the menu item to the screen.
    *
    * @param target The sf::RenderTarget where the menu item will be drawn.
    * @param states Additional render states (optional).
    */
   void MenuItem::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_text);
   }

   /**
    * @brief Deselects the menu item.
    *
    * Deselects the menu item, changing its appearance.
    */
   void MenuItem::deselect()
   {
      m_selected = false;
      m_text.setFillColor(sf::Color::White);
   }

   /**
    * @brief Selects the menu item.
    *
    * Selects the menu item, changing its appearance.
    */
   void MenuItem::select()
   {
      m_selected = true;
      m_text.setFillColor(sf::Color::Green);
   }

   /**
    * @brief Checks whether the menu item is selected.
    *
    * @return true if the menu item is selected, false otherwise.
    */
   bool MenuItem::isSelected() const
   {
      return m_selected;
   }

   /**
    * @brief Returns the menu item text.
    *
    * @return The menu item text.
    */
   std::string MenuItem::getText() const
   {
      return m_text.getString();
   }
}