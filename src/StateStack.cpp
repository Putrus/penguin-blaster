#include "../inc/StateEnd.h"
#include "../inc/StateGame.h"
#include "../inc/StateGuide.h"
#include "../inc/StateMenu.h"
#include "../inc/StateStack.h"

namespace bb
{
   /**
    * @brief Default constructor for StateStack.
    *
    * Initializes the game state stack without a starting state.
    */
   StateStack::StateStack()
   {
   }

   /**
    * @brief StateStack constructor with a start state.
    *
    * Initializes the game state stack with a specified starting state.
    *
    * @param start_state_id Identifier of the state to set as the initial state.
    */
   StateStack::StateStack(StateID start_state_id)
   {
      pushState(start_state_id);
   }

   /**
    * @brief Draws the state stack.
    *
    * Implementation of sf::Drawable. Draws the objects on the state stack.
    *
    * @param target The sf::RenderTarget to draw the state stack on.
    * @param states Additional render states (optional).
    */
   void StateStack::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      // draw only the top element of the stack
      if (!m_stack.empty())
      {
         target.draw(*m_stack.back(), states);
      }
   }

   /**
    * @brief Handles SFML events on the state stack.
    *
    * Implementation from Eventable. Forwards events to the current top state.
    *
    * @param event The SFML event to handle.
    */
   void StateStack::event(const sf::Event& event)
   {
      // forward events only to the top element on the stack
      if (!m_stack.empty())
      {
         m_stack.back()->event(event);
      }
      // apply pending actions
      applyPendingActions();
   }

   /**
    * @brief Updates the state stack.
    *
    * Implementation from Updatable. Updates the top state on the stack.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateStack::update(float dt)
   {
      // update only the top element on the stack
      if (!m_stack.empty())
      {
         m_stack.back()->update(dt);
      }
      // apply pending actions
      applyPendingActions();
   }

   /**
    * @brief Pops a state from the stack.
    *
    * Removes the state from the top of the stack.
    */
   void StateStack::popState()
   {
      m_pending_actions.push_back({ PendingAction::Action::POP });
   }

   /**
    * @brief Pushes a new state onto the stack.
    *
    * Adds a new state to the stack, accepting a state identifier and an optional parameter.
    *
    * @param id Identifier of the state to push onto the stack.
    * @param param Parameter passed to the new state (optional).
    */
   void StateStack::pushState(StateID id, int param/* = 0*/)
   {
      m_pending_actions.push_back({ PendingAction::Action::PUSH, id, param });
   }

   /**
    * @brief Applies pending actions on the stack.
    *
    * Applies pending actions such as pushing or popping states on the stack.
    */
   void StateStack::applyPendingActions()
   {
      // execute pending actions: depending on the action either remove the state from the stack or add it
      // polymorphism is used here because the stack stores shared_ptr<State>, and added objects are derived classes
      for (const auto& pending_action : m_pending_actions)
      {
         switch (pending_action.action)
         {
         case PendingAction::Action::POP:
            m_stack.pop_back();
            break;
         case PendingAction::Action::PUSH:
            switch (pending_action.stateId)
            {
            case StateID::MENU:
               m_stack.push_back(std::make_unique<StateMenu>(this));
               break;
            case StateID::GAME:
               m_stack.push_back(std::make_unique<StateGame>(this, pending_action.param));
               break;
            case StateID::GUIDE:
               m_stack.push_back(std::make_unique<StateGuide>(this));
               break;
            case StateID::END:
               m_stack.push_back(std::make_unique<StateEnd>(this, pending_action.param));
               break;
            case StateID::NONE:
            default:
               throw std::runtime_error("StateStack::applyPendingActions Wrong stack id");
               break;
            }
            break;
         default:
            throw std::runtime_error("StateStack::applyPendingActions Wrong pending action");
            break;
         }
      }
      // executed pending actions, so none remain
      m_pending_actions.clear();
   }
}