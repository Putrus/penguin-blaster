/**
 * @file Block.cpp
 * @brief Definition of the Block class
 */

#include "../inc/Block.h"
#include "../inc/Context.h"

namespace bb
{
   /**
    * @brief Block constructor.
    *
    * Initializes a block object based on its type and position.
    *
    * @param type The block type.
    * @param position The block position.
    */
   Block::Block(BlockType type, const sf::Vector2f& position) : m_type(type)
   {
      m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::BLOCKS));
      m_sprite.setPosition(position);
      int rand_x = (std::rand() % 9) * 32;
      int y = (int)type * 32;
      m_sprite.setTextureRect(sf::IntRect(rand_x, y, 32, 32));
   }

   /**
    * @brief Draws the block.
    *
    * sf::Drawable implementation. Draws the block object to the screen.
    *
    * @param target The sf::RenderTarget where the block will be drawn.
    * @param states Additional render states (optional).
    */
   void Block::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   /**
    * @brief Returns the collision rectangle of the block.
    *
    * Collisionable implementation. Returns the block's collision rectangle.
    *
    * @return The block's collision rectangle.
    */
   sf::FloatRect Block::getCollisionRect() const
   {
      return sf::FloatRect(m_sprite.getPosition().x,
         m_sprite.getPosition().y, (float)m_sprite.getTextureRect().width,
         (float)m_sprite.getTextureRect().height);
   }

   /**
    * @brief Returns the block type.
    *
    * @return The block type.
    */
   BlockType Block::getType() const
   {
      return m_type;
   }

   /**
    * @brief Returns the block position.
    *
    * @return The block position.
    */
   sf::Vector2f Block::getPosition() const
   {
      return m_sprite.getPosition();
   }
}