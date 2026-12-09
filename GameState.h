#pragma once

// ============================================================
//  GameState.h
//  *** STUB for Stage 1 ***
//  Full implementation arrives in Stage 3 (Physics & Entities).
//
//  For now it displays a placeholder screen so every state
//  transition can be tested end-to-end before the game loop
//  is written.
// ============================================================

#include "State.h"
#include <SFML/Graphics.hpp>
#include <memory>

class GameState : public State
{
public:
    explicit GameState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update    (float deltaTime)          override;
    void render    (sf::RenderWindow& window) override;

private:
    sf::Font m_font;
    std::unique_ptr<sf::Text> m_placeholderText;
    std::unique_ptr<sf::Text> m_hintText;

    sf::RectangleShape m_background;
};
