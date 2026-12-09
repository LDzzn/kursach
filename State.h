#pragma once

// ============================================================
//  State.h
//  Abstract base class for all game states.
//  Every state gets a reference to Game so it can trigger
//  transitions via game.changeState(...).
// ============================================================

#include <SFML/Graphics.hpp>

// Forward declaration — avoids circular header dependency
class Game;

class State
{
public:
    explicit State(Game& game) : m_game(game) {}

    // Non-copyable / non-movable (states own resources)
    State(const State&)            = delete;
    State& operator=(const State&) = delete;
    State(State&&)                 = delete;
    State& operator=(State&&)      = delete;

    virtual ~State() = default;

    // ---------------------------------------------------------
    //  The three methods every state must implement.
    // ---------------------------------------------------------

    /// Called once per event in the SFML event queue.
    virtual void handleEvent(const sf::Event& event) = 0;

    /// Called once per frame; deltaTime is capped to avoid
    /// spiral-of-death on very slow frames.
    virtual void update(float deltaTime) = 0;

    /// Called once per frame after update().
    virtual void render(sf::RenderWindow& window) = 0;

protected:
    Game& m_game; ///< Reference to the owning Game object
};
