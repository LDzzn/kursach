#pragma once

// ============================================================
//  Game.h
//  Central class: owns the window, the game loop, and the
//  active State.  All state transitions go through here.
// ============================================================

#include <SFML/Graphics.hpp>
#include <memory>
#include "State.h"

class Game
{
public:
    Game();

    /// Starts the main loop; returns when the window is closed.
    void run();

    // ---------------------------------------------------------
    //  State management
    // ---------------------------------------------------------

    /// Request a state change. The swap happens at the START of
    /// the next frame so the caller's stack frame is never
    /// invalidated mid-execution.
    void changeState(std::unique_ptr<State> newState);

    // ---------------------------------------------------------
    //  Public data – shared between states
    // ---------------------------------------------------------

    sf::RenderWindow window;

    int unlockedLevels = 1;  ///< Levels 1..unlockedLevels are selectable
    int currentLevel   = 1;  ///< Level that will be loaded by GameState

private:
    void processEvents();
    void update(float deltaTime);
    void render();

    std::unique_ptr<State> m_currentState; ///< Active state
    std::unique_ptr<State> m_pendingState; ///< Deferred next state
};
