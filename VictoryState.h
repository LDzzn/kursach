#pragma once

// ============================================================
//  VictoryState.h
//  Shown when the player finishes all 8 levels.
//  Features: falling confetti particles + congratulatory text.
// ============================================================

#include "State.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <random>

// ── Confetti particle ─────────────────────────────────────────
struct Confetti
{
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color    color;
    float        rotation      = 0.f;
    float        rotationSpeed = 0.f;
};

// ─────────────────────────────────────────────────────────────
class VictoryState : public State
{
public:
    explicit VictoryState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update    (float deltaTime)          override;
    void render    (sf::RenderWindow& window) override;

private:
    void spawnConfetti();

    sf::Font m_font;

    std::unique_ptr<sf::Text> m_titleText;
    std::unique_ptr<sf::Text> m_subtitleText;
    std::unique_ptr<sf::Text> m_promptText;

    static constexpr int     CONFETTI_COUNT = 120;
    std::vector<Confetti>    m_confetti;
    sf::RectangleShape       m_confettiShape; ///< Reused each frame
    sf::RectangleShape       m_background;

    std::mt19937 m_rng;
};
