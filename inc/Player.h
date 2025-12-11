/**
 * @file Player.h
 * @brief Deklaracja klasy Player
 */

#pragma once

#include <SFML/Graphics.hpp>

#include "Block.h"
#include "Bomb.h"
#include "Eventable.h"
#include "PlayerSprite.h"

namespace bb
{
   class StateGame;

   /**
    * @class Player
    * @brief Klasa reprezentuj¹ca gracza w grze.
    *
    * Klasa Player dziedziczy po klasach Collisionable, sf::Drawable, Eventable i Updatable,
    * implementuj¹c gracza, który ma kolizje, mo¿na go rysowaæ, obs³ugiwaæ zdarzenia oraz aktualizowaæ.
    */
   class Player final : public Collisionable, public sf::Drawable,
      public Eventable, public Updatable
   {
   public:
      Player(int id, const sf::Vector2f& position, StateGame& game);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;
      sf::FloatRect getCollisionRect() const override;

      sf::FloatRect getCollisionRectBlocks() const;

      int getBombs() const;
      void setBombs(int bombs);

      sf::Vector2f getPosition() const;
      void setPosition(const sf::Vector2f& position);

      bool isDead() const;
      bool isDying() const;
      void setDying(bool dead);

      void randomSound();

   private:
      PlayerSprite m_sprite; //sprite gracza
      sf::FloatRect m_collision_rect; //prostok¹t kolizji w przypadku eksplozji i ulepszeñ
      sf::FloatRect m_collision_rect_blocks; //prostok¹t kolizji tylko w przypadku bloków
      sf::Vector2f m_direction = sf::Vector2f(); //kierunek w jakim siê porusza gracz
      float m_speed = 1.f; //szybkoœæ gracza
      int m_id = 0; //id gracza
      int m_bombs = 1; //liczba bomb jakie mo¿e po³o¿yæ gracz na raz
      BombType m_bomb_type = BombType::Normal; //typ bomb gracza
      sf::Keyboard::Key m_keys[5] = {}; //przyciski przypisane do gracza

      StateGame& m_game; //referencja do gry aby gracz móg³ umieszczaæ tam bomby i graæ dŸwiêki
   };
}