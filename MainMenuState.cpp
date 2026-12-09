// ============================================================
//  MainMenuState.cpp
// ============================================================

#include "MainMenuState.h"
#include "Game.h"
#include "LevelSelectState.h"
#include "Constants.h"

#include <cmath>   // std::sin, std::fmod, std::sqrt
#include <numbers> // std::numbers::pi_v (C++20)

// ─────────────────────────────────────────────────────────────
//  Helper: centre a text object on a given screen position
// ─────────────────────────────────────────────────────────────
static void centreText(sf::Text& text, float x, float y)
{
    const auto bounds = text.getLocalBounds();
    text.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });
    text.setPosition({ x, y });
}

// ─────────────────────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────────────────────
MainMenuState::MainMenuState(Game& game)
    : State(game)
    , m_rng(std::random_device{}())
    , m_fireflyShape(5.f) // radius 5 px
{
    // ── Load font ─────────────────────────────────────────────
    if (!m_font.openFromFile(Constants::FONT_PATH))
    {
        // Fallback: font in the working directory
        m_font.openFromFile("Boucissu.ttf");
    }

    // ── Background ────────────────────────────────────────────
    m_background.setSize({
        static_cast<float>(Constants::WINDOW_WIDTH),
        static_cast<float>(Constants::WINDOW_HEIGHT)
    });
    m_background.setFillColor(sf::Color(8, 20, 8)); // deep forest night

    // ── Title text ────────────────────────────────────────────
    m_titleText = std::make_unique<sf::Text>(m_font, "Forest Stickman", 76u);
    m_titleText->setFillColor(sf::Color(180, 255, 130));
    m_titleText->setOutlineColor(sf::Color(20, 70, 20));
    m_titleText->setOutlineThickness(4.f);
    centreText(*m_titleText,
               Constants::WINDOW_WIDTH  / 2.f,
               Constants::WINDOW_HEIGHT / 2.f - 180.f);

    // ── Play button ───────────────────────────────────────────
    m_playText = std::make_unique<sf::Text>(m_font, "Play", 46u);
    m_playText->setFillColor(sf::Color::White);
    centreText(*m_playText,
               Constants::WINDOW_WIDTH / 2.f,
               Constants::WINDOW_HEIGHT / 2.f + 20.f);

    // ── Exit button ───────────────────────────────────────────
    m_exitText = std::make_unique<sf::Text>(m_font, "Exit", 46u);
    m_exitText->setFillColor(sf::Color(160, 160, 160));
    centreText(*m_exitText,
               Constants::WINDOW_WIDTH / 2.f,
               Constants::WINDOW_HEIGHT / 2.f + 100.f);

    initFireflies();
}

// ─────────────────────────────────────────────────────────────
//  Firefly helpers
// ─────────────────────────────────────────────────────────────
void MainMenuState::initFireflies()
{
    const float W = static_cast<float>(Constants::WINDOW_WIDTH);
    const float H = static_cast<float>(Constants::WINDOW_HEIGHT);

    std::uniform_real_distribution<float> distX(0.f, W);
    std::uniform_real_distribution<float> distY(0.f, H);
    std::uniform_real_distribution<float> distV(-25.f, 25.f);
    std::uniform_real_distribution<float> distPeriod(0.8f, 3.f);
    std::uniform_real_distribution<float> distPhase(0.f, 6.28f);

    m_fireflies.clear();
    m_fireflies.reserve(FIREFLY_COUNT);

    for (int i = 0; i < FIREFLY_COUNT; ++i)
    {
        Firefly f;
        f.position    = { distX(m_rng), distY(m_rng) };
        f.velocity    = { distV(m_rng), distV(m_rng) };
        f.glowPeriod  = distPeriod(m_rng);
        f.glowTimer   = distPhase(m_rng); // random starting phase
        m_fireflies.push_back(f);
    }
}

void MainMenuState::updateFireflies(float dt)
{
    const float W = static_cast<float>(Constants::WINDOW_WIDTH);
    const float H = static_cast<float>(Constants::WINDOW_HEIGHT);

    // Small random nudge per frame to give organic wandering
    std::uniform_real_distribution<float> jitter(-40.f, 40.f);
    constexpr float MAX_SPEED = 45.f;

    for (auto& f : m_fireflies)
    {
        // ── Nudge velocity (organic drift)
        f.velocity.x += jitter(m_rng) * dt;
        f.velocity.y += jitter(m_rng) * dt;

        // ── Clamp speed
        const float speed = std::sqrt(
            f.velocity.x * f.velocity.x +
            f.velocity.y * f.velocity.y);
        if (speed > MAX_SPEED)
            f.velocity = (f.velocity / speed) * MAX_SPEED;

        // ── Move
        f.position += f.velocity * dt;

        // ── Wrap around screen edges
        if (f.position.x < 0.f)  f.position.x += W;
        if (f.position.x > W)    f.position.x -= W;
        if (f.position.y < 0.f)  f.position.y += H;
        if (f.position.y > H)    f.position.y -= H;

        // ── Sinusoidal glow (alpha 50..230)
        f.glowTimer += dt;
        const float phase = std::fmod(f.glowTimer, f.glowPeriod) / f.glowPeriod;
        constexpr float PI2 = static_cast<float>(std::numbers::pi * 2.0);
        f.alpha = 50.f + 180.f * (0.5f + 0.5f * std::sin(phase * PI2));
    }
}

void MainMenuState::renderFireflies(sf::RenderWindow& window)
{
    for (const auto& f : m_fireflies)
    {
        m_fireflyShape.setPosition(f.position);
        m_fireflyShape.setFillColor(sf::Color(
            210, 255, 110,
            static_cast<std::uint8_t>(f.alpha)
        ));
        window.draw(m_fireflyShape);
    }
}

// ─────────────────────────────────────────────────────────────
//  State interface
// ─────────────────────────────────────────────────────────────
void MainMenuState::handleEvent(const sf::Event& event)
{
    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (!key) return;

    switch (key->code)
    {
    case sf::Keyboard::Key::Up:
    case sf::Keyboard::Key::W:
        m_selectedItem = (m_selectedItem - 1 + 2) % 2;
        break;

    case sf::Keyboard::Key::Down:
    case sf::Keyboard::Key::S:
        m_selectedItem = (m_selectedItem + 1) % 2;
        break;

    case sf::Keyboard::Key::Enter:
    case sf::Keyboard::Key::Space:
        if (m_selectedItem == 0)
            m_game.changeState(std::make_unique<LevelSelectState>(m_game));
        else
            m_game.window.close();
        break;

    default:
        break;
    }
}

void MainMenuState::update(float deltaTime)
{
    updateFireflies(deltaTime);

    // Highlight the selected item in yellow; dim the other one
    m_playText->setFillColor(
        m_selectedItem == 0 ? sf::Color(255, 235, 60) : sf::Color(220, 220, 220));
    m_exitText->setFillColor(
        m_selectedItem == 1 ? sf::Color(255, 235, 60) : sf::Color(160, 160, 160));
}

void MainMenuState::render(sf::RenderWindow& window)
{
    window.draw(m_background);
    renderFireflies(window);
    window.draw(*m_titleText);
    window.draw(*m_playText);
    window.draw(*m_exitText);
}
