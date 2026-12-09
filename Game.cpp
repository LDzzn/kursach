// ============================================================
//  Game.cpp
// ============================================================

#include "Game.h"
#include "MainMenuState.h"
#include "Constants.h"

#include <algorithm> // std::min

Game::Game()
    : window(
        sf::VideoMode({ Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT }),
        Constants::WINDOW_TITLE,
        sf::Style::Titlebar | sf::Style::Close
      )
{
    window.setFramerateLimit(Constants::FRAMERATE_CAP);

    // Launch straight into the main menu
    m_currentState = std::make_unique<MainMenuState>(*this);
}

// ─────────────────────────────────────────────────────────────
//  Main loop
// ─────────────────────────────────────────────────────────────
void Game::run()
{
    sf::Clock clock;

    while (window.isOpen())
    {
        // ── Apply a pending state change at the very start of
        //    each frame, so the previous state's destructor runs
        //    before we enter update/render again.
        if (m_pendingState)
        {
            m_currentState = std::move(m_pendingState);
            m_pendingState = nullptr;
        }

        // ── Delta time: capped at 50 ms (= 20 fps minimum) to
        //    prevent physics from exploding on slow frames.
        const float rawDt     = clock.restart().asSeconds();
        const float deltaTime = std::min(rawDt, 0.05f);

        processEvents();
        update(deltaTime);
        render();
    }
}

// ─────────────────────────────────────────────────────────────
//  Private helpers
// ─────────────────────────────────────────────────────────────

void Game::processEvents()
{
    // SFML 3: pollEvent() returns std::optional<sf::Event>
    while (const auto event = window.pollEvent())
    {
        // Always handle the window-close button globally
        if (event->is<sf::Event::Closed>())
        {
            window.close();
            return;
        }

        // Delegate everything else to the current state
        if (m_currentState)
            m_currentState->handleEvent(*event);
    }
}

void Game::update(float deltaTime)
{
    if (m_currentState)
        m_currentState->update(deltaTime);
}

void Game::render()
{
    window.clear(sf::Color(10, 20, 10)); // dark forest default clear

    if (m_currentState)
        m_currentState->render(window);

    window.display();
}

void Game::changeState(std::unique_ptr<State> newState)
{
    // Store as pending; will be swapped at the top of the next frame
    m_pendingState = std::move(newState);
}
