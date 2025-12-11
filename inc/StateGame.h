/**
 * @file StateGame.h
 * @brief Declaration of the StateGame class
 */

#pragma once

#include "Block.h"
#include "Bomb.h"
#include "Explosion.h"
#include "Player.h"
#include "State.h"
#include "Upgrade.h"

namespace bb
{
   /**
    * @class StateGame
    * @brief Class representing the game state.
    *
    * The StateGame class inherits from the State class and implements specific behavior for the game state.
    * It is responsible for managing game elements such as blocks, bombs, explosions, players, upgrades, etc.
    */
   class StateGame : public State
   {
   public:
      StateGame(StateStack* stack, int players);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;

      friend class Player; // without this, the player cannot access private methods and fields of StateGame

   private:
      void checkEnd();

      // destructions
      void updateDestructions(float dt);
      void addDestruction(float x, float y);

      // blocks
      void initializeBlocks();
      void addBlock(BlockType type, float x, float y);

      // bombs
      void updateBombs(float dt);
      void addBomb(BombType type, float x, float y, int player_id);

      // explosions
      void updateExplosions(float dt);
      void addExplosion(BombType type, float x, float y);

      // players
      void initializePlayers(int players);
      void updatePlayers(float dt);

      // upgrades
      void updateUpgrades(float dt);
      void addUpgrade(UpgradeType type, float x, float y);

      // sounds
      void updateSounds();
      void playSound(SoundID id);

      std::vector<AnimatedSprite> m_destructions; // destructions are simple objects and do not have their own class
      std::vector<std::shared_ptr<Block>> m_blocks;
      std::vector<std::shared_ptr<Bomb>> m_bombs;
      std::vector<std::shared_ptr<Explosion>> m_explosions;
      std::vector<std::shared_ptr<Player>> m_players;
      std::vector<std::shared_ptr<Upgrade>> m_upgrades;
      std::vector<std::shared_ptr<sf::Sound>> m_sounds;
   };
}
