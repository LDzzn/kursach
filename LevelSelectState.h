#pragma once

// ============================================================
//  LevelSelectState.h
//  Grid of 8 level buttons (4 × 2).
//  Locked buttons are greyed out and non-selectable.
//  Progress is read from Game::unlockedLevels.
// ============================================================

#include "State.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

class LevelSelectState : public State
{
public:
    explicit LevelSelectState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update    (float deltaTime)          override;
    void render    (sf::RenderWindow& window) override;

private:
    void buildGrid();   ///< Creates the button grid based on current progress

    // ── Layout constants
    static constexpr int LEVELS_PER_ROW = 4;
    static constexpr int ROWS           = 2;

    // ── A single level button (shape + label bundled)
    struct LevelButton
    {
        sf::RectangleShape          shape;
        std::unique_ptr<sf::Text>   label;
        bool                        unlocked = false;
    };

    // ── Assets
    sf::Font m_font;

    std::unique_ptr<sf::Text> m_titleText;
    std::unique_ptr<sf::Text> m_hintText;

    // ── Data
    std::vector<LevelButton> m_buttons;
    int                      m_selectedIndex = 0; ///< 0..TOTAL_LEVELS-1

    sf::RectangleShape m_background;
};
