/**
 * @file Resources.h
 * @brief Declaration of the Resources class
 */

#pragma once

#include "ResourceManager.h"

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

namespace bb
{
   /**
    * @enum FontID
    * @brief Font identifiers.
    */
   enum class FontID : int
   {
      PIXEL = 0
   };

   /**
    * @enum TextureID
    * @brief Texture identifiers.
    */
   enum class TextureID : int
   {
      PENGUIN0 = 0,
      PENGUIN1,
      PENGUIN2,
      PENGUIN3,
      BOMBS,
      EXPLOSIONS,
      BLOCKS,
      DESTRUCTION,
      UPGRADES
   };

   /**
    * @enum SoundID
    * @brief Sound identifiers.
    */
   enum class SoundID : int
   {
      UPGRADE = 0,
      EXPLOSION,
      DEAD0,
      DEAD1,
      DEAD2,
      DEAD3,
      DEAD4,
      CALL0,
      CALL1,
      CALL2,
      BOMB0,
      BOMB1,
      BOMB2
   };

   /**
    * @typedef FontManager
    * @brief Type defining the font manager.
    */
   typedef ResourceManager<FontID, sf::Font> FontManager;

   /**
    * @typedef TextureManager
    * @brief Type defining the texture manager.
    */
   typedef ResourceManager<TextureID, sf::Texture> TextureManager;

   /**
    * @typedef SoundManager
    * @brief Type defining the sound manager.
    */
   typedef ResourceManager<SoundID, sf::SoundBuffer> SoundManager;

   /**
    * @class Resources
    * @brief Class managing the game's resources.
    *
    * The Resources class manages fonts, textures, and sounds in the game,
    * allowing them to be loaded and retrieved.
    */
   class Resources final
   {
   public:
      Resources();

      const sf::Font& getFont(FontID id) const;
      const sf::Texture& getTexture(TextureID id) const;
      const sf::SoundBuffer& getSound(SoundID id) const;

   private:
      void load();
      void loadFonts();
      void loadTextures();
      void loadSounds();

      FontManager m_font_manager;
      TextureManager m_texture_manager;
      SoundManager m_sound_manager;
   };
}
