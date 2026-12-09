#pragma once

// ============================================================
//  GameOverState.h
//  Shown when the player dies.
//  Options: Restart Level | Back to Main Menu
// ============================================================

#include "State.h"
#include <SFML/Graphics.hpp>
#include <memory>

class GameOverState : public State
{
public:
    explicit GameOverState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update    (float deltaTime)          override;
    void render    (sf::RenderWindow& window) override;

private:
    sf::Font m_font;

    std::unique_ptr<sf::Text> m_titleText;
    std::unique_ptr<sf::Text> m_restartText;
    std::unique_ptr<sf::Text> m_menuText;

    int m_selectedItem = 0; ///< 0 = Restart, 1 = Main Menu

    /// Dark semi-transparent overlay drawn on top of the frozen game frame
    sf::RectangleShape m_overlay;
};
