// ============================================================
//  GameOverState.cpp
// ============================================================

#include "GameOverState.h"
#include "Game.h"
#include "GameState.h"
#include "MainMenuState.h"
#include "Constants.h"

static void centreText(sf::Text& text, float x, float y)
{
    const auto b = text.getLocalBounds();
    text.setOrigin({ b.position.x + b.size.x / 2.f,
                     b.position.y + b.size.y / 2.f });
    text.setPosition({ x, y });
}

// ─────────────────────────────────────────────────────────────
GameOverState::GameOverState(Game& game)
    : State(game)
{
    if (!m_font.openFromFile(Constants::FONT_PATH))
        m_font.openFromFile("Boucissu.ttf");

    // ── Dark overlay (drawn first, on top of whatever was rendered)
    m_overlay.setSize({
        static_cast<float>(Constants::WINDOW_WIDTH),
        static_cast<float>(Constants::WINDOW_HEIGHT)
    });
    m_overlay.setFillColor(sf::Color(0, 0, 0, 175));

    const float cx = Constants::WINDOW_WIDTH  / 2.f;
    const float cy = Constants::WINDOW_HEIGHT / 2.f;

    // ── "You Died" title
    m_titleText = std::make_unique<sf::Text>(m_font, "You Died...", 80u);
    m_titleText->setFillColor(sf::Color(220, 45, 45));
    m_titleText->setOutlineColor(sf::Color(90, 0, 0));
    m_titleText->setOutlineThickness(4.f);
    centreText(*m_titleText, cx, cy - 120.f);

    // ── Restart option
    m_restartText = std::make_unique<sf::Text>(m_font, "Restart Level", 44u);
    m_restartText->setFillColor(sf::Color::White);
    centreText(*m_restartText, cx, cy + 30.f);

    // ── Main menu option
    m_menuText = std::make_unique<sf::Text>(m_font, "Main Menu", 44u);
    m_menuText->setFillColor(sf::Color(160, 160, 160));
    centreText(*m_menuText, cx, cy + 110.f);
}

// ─────────────────────────────────────────────────────────────
void GameOverState::handleEvent(const sf::Event& event)
{
    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (!key) return;

    switch (key->code)
    {
    case sf::Keyboard::Key::Up:
    case sf::Keyboard::Key::W:
        m_selectedItem = 0;
        break;

    case sf::Keyboard::Key::Down:
    case sf::Keyboard::Key::S:
        m_selectedItem = 1;
        break;

    case sf::Keyboard::Key::Enter:
    case sf::Keyboard::Key::Space:
        if (m_selectedItem == 0)
            // Restart: re-enter GameState with the same level number
            m_game.changeState(std::make_unique<GameState>(m_game));
        else
            m_game.changeState(std::make_unique<MainMenuState>(m_game));
        break;

    default:
        break;
    }
}

void GameOverState::update(float /*deltaTime*/)
{
    m_restartText->setFillColor(
        m_selectedItem == 0 ? sf::Color(255, 235, 60) : sf::Color::White);
    m_menuText->setFillColor(
        m_selectedItem == 1 ? sf::Color(255, 235, 60) : sf::Color(160, 160, 160));
}

void GameOverState::render(sf::RenderWindow& window)
{
    // NOTE: In Stage 3 we will first render the frozen game world,
    // then draw the overlay on top for the "faded background" effect.
    window.draw(m_overlay);
    window.draw(*m_titleText);
    window.draw(*m_restartText);
    window.draw(*m_menuText);
}
