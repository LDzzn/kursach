#pragma once

// ============================================================
//  MainMenuState.h
//  Main menu with animated firefly background.
//  Menu items: [Play] → LevelSelectState | [Exit] → close
// ============================================================

#include "State.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <random>

// ── Firefly particle ─────────────────────────────────────────
struct Firefly
{
    sf::Vector2f position;
    sf::Vector2f velocity;
    float        glowTimer    = 0.f; ///< Running timer for glow cycle
    float        glowPeriod   = 1.f; ///< Period of one full glow cycle
    float        alpha        = 255.f;
};

// ─────────────────────────────────────────────────────────────
class MainMenuState : public State
{
public:
    explicit MainMenuState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update    (float deltaTime)          override;
    void render    (sf::RenderWindow& window) override;

private:
    // ── Firefly helpers
    void initFireflies  ();
    void updateFireflies(float dt);
    void renderFireflies(sf::RenderWindow& window);

    // ── Assets
    sf::Font m_font;

    // sf::Text requires a font in its constructor (SFML 3),
    // so we use unique_ptr to defer construction until after
    // the font is loaded.
    std::unique_ptr<sf::Text> m_titleText;
    std::unique_ptr<sf::Text> m_playText;
    std::unique_ptr<sf::Text> m_exitText;

    // ── Menu state
    int m_selectedItem = 0; ///< 0 = Play, 1 = Exit

    // ── Firefly system
    static constexpr int FIREFLY_COUNT = 45;
    std::vector<Firefly> m_fireflies;
    std::mt19937         m_rng;          ///< Mersenne-Twister RNG
    sf::CircleShape      m_fireflyShape; ///< Reused each frame (avoids alloc)

    // ── Background
    sf::RectangleShape m_background;
};
