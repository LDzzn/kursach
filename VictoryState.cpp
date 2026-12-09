// ============================================================
//  VictoryState.cpp
// ============================================================

#include "VictoryState.h"
#include "Game.h"
#include "MainMenuState.h"
#include "Constants.h"

#include <array>

static void centreText(sf::Text& text, float x, float y)
{
    const auto b = text.getLocalBounds();
    text.setOrigin({ b.position.x + b.size.x / 2.f,
                     b.position.y + b.size.y / 2.f });
    text.setPosition({ x, y });
}

// ─────────────────────────────────────────────────────────────
VictoryState::VictoryState(Game& game)
    : State(game)
    , m_confettiShape({ 14.f, 7.f }) // wide, flat rectangle = confetti piece
    , m_rng(std::random_device{}())
{
    if (!m_font.openFromFile(Constants::FONT_PATH))
        m_font.openFromFile("Boucissu.ttf");

    m_background.setSize({
        static_cast<float>(Constants::WINDOW_WIDTH),
        static_cast<float>(Constants::WINDOW_HEIGHT)
    });
    m_background.setFillColor(sf::Color(8, 22, 8));

    const float cx = Constants::WINDOW_WIDTH  / 2.f;

    // ── Big "You Win!" title
    m_titleText = std::make_unique<sf::Text>(m_font, "You Win!", 88u);
    m_titleText->setFillColor(sf::Color(255, 235, 50));
    m_titleText->setOutlineColor(sf::Color(160, 110, 0));
    m_titleText->setOutlineThickness(5.f);
    centreText(*m_titleText, cx, 200.f);

    // ── Subtitle
    m_subtitleText = std::make_unique<sf::Text>(
        m_font,
        "You gathered every mushroom\nand found your way home!",
        36u);
    m_subtitleText->setFillColor(sf::Color(190, 255, 190));
    centreText(*m_subtitleText, cx, 370.f);

    // ── Continue prompt
    m_promptText = std::make_unique<sf::Text>(
        m_font, "Press Enter to return to the menu", 28u);
    m_promptText->setFillColor(sf::Color(140, 140, 140));
    centreText(*m_promptText, cx, 570.f);

    spawnConfetti();
}

// ─────────────────────────────────────────────────────────────
void VictoryState::spawnConfetti()
{
    static constexpr std::array<sf::Color, 7> PALETTE = {
        sf::Color::Red,   sf::Color::Yellow,  sf::Color::Green,
        sf::Color::Cyan,  sf::Color::Magenta, sf::Color::White,
        sf::Color(255, 140, 0) // orange
    };

    std::uniform_real_distribution<float> distX(
        0.f, static_cast<float>(Constants::WINDOW_WIDTH));
    std::uniform_real_distribution<float> distVX(-80.f,  80.f);
    std::uniform_real_distribution<float> distVY( 40.f, 220.f);
    std::uniform_real_distribution<float> distRot(-200.f, 200.f);
    std::uniform_int_distribution<int>    distCol(
        0, static_cast<int>(PALETTE.size()) - 1);

    m_confetti.clear();
    m_confetti.reserve(CONFETTI_COUNT);

    for (int i = 0; i < CONFETTI_COUNT; ++i)
    {
        Confetti c;
        c.position      = { distX(m_rng), -20.f }; // start above the screen
        c.velocity      = { distVX(m_rng), distVY(m_rng) };
        c.color         = PALETTE[distCol(m_rng)];
        c.rotationSpeed = distRot(m_rng);
        m_confetti.push_back(c);
    }
}

// ─────────────────────────────────────────────────────────────
void VictoryState::handleEvent(const sf::Event& event)
{
    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (!key) return;

    if (key->code == sf::Keyboard::Key::Enter  ||
        key->code == sf::Keyboard::Key::Space  ||
        key->code == sf::Keyboard::Key::Escape)
    {
        m_game.changeState(std::make_unique<MainMenuState>(m_game));
    }
}

void VictoryState::update(float dt)
{
    constexpr float GRAVITY = 60.f;
    const float     H       = static_cast<float>(Constants::WINDOW_HEIGHT);
    const float     W       = static_cast<float>(Constants::WINDOW_WIDTH);

    std::uniform_real_distribution<float> distX(0.f, W);
    std::uniform_real_distribution<float> distVY(40.f, 220.f);

    for (auto& c : m_confetti)
    {
        c.velocity.y += GRAVITY * dt;
        c.position   += c.velocity * dt;
        c.rotation   += c.rotationSpeed * dt;

        // Recycle pieces that fall off the bottom
        if (c.position.y > H + 20.f)
        {
            c.position = { distX(m_rng), -20.f };
            c.velocity.y = distVY(m_rng);
        }
    }
}

void VictoryState::render(sf::RenderWindow& window)
{
    window.draw(m_background);

    for (const auto& c : m_confetti)
    {
        m_confettiShape.setFillColor(c.color);
        m_confettiShape.setPosition(c.position);
        m_confettiShape.setRotation(sf::degrees(c.rotation));
        window.draw(m_confettiShape);
    }

    window.draw(*m_titleText);
    window.draw(*m_subtitleText);
    window.draw(*m_promptText);
}
