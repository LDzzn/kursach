// ============================================================
//  GameState.cpp  (STUB — will be replaced in Stage 3)
// ============================================================

#include "GameState.h"
#include "Game.h"
#include "GameOverState.h"
#include "VictoryState.h"
#include "MainMenuState.h"
#include "Constants.h"

static void centreText(sf::Text& text, float x, float y)
{
    const auto b = text.getLocalBounds();
    text.setOrigin({ b.position.x + b.size.x / 2.f,
                     b.position.y + b.size.y / 2.f });
    text.setPosition({ x, y });
}

GameState::GameState(Game& game)
    : State(game)
{
    if (!m_font.openFromFile(Constants::FONT_PATH))
        m_font.openFromFile("Boucissu.ttf");

    m_background.setSize({
        static_cast<float>(Constants::WINDOW_WIDTH),
        static_cast<float>(Constants::WINDOW_HEIGHT)
    });
    m_background.setFillColor(sf::Color(18, 45, 18));

    const float cx = Constants::WINDOW_WIDTH  / 2.f;
    const float cy = Constants::WINDOW_HEIGHT / 2.f;

    m_placeholderText = std::make_unique<sf::Text>(
        m_font,
        "LEVEL " + std::to_string(game.currentLevel),
        72u);
    m_placeholderText->setFillColor(sf::Color(200, 255, 160));
    centreText(*m_placeholderText, cx, cy - 60.f);

    m_hintText = std::make_unique<sf::Text>(
        m_font,
        "[Stage 3: game world goes here]\n\n"
        "Esc = Menu     G = Game Over (test)     V = Victory (test)",
        24u);
    m_hintText->setFillColor(sf::Color(130, 180, 130));
    centreText(*m_hintText, cx, cy + 60.f);
}

// ─────────────────────────────────────────────────────────────
void GameState::handleEvent(const sf::Event& event)
{
    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (!key) return;

    switch (key->code)
    {
    case sf::Keyboard::Key::Escape:
        m_game.changeState(std::make_unique<MainMenuState>(m_game));
        break;

    // ── Debug shortcuts to test state transitions ────────────
    case sf::Keyboard::Key::G:
        m_game.changeState(std::make_unique<GameOverState>(m_game));
        break;
    case sf::Keyboard::Key::V:
        m_game.changeState(std::make_unique<VictoryState>(m_game));
        break;

    default:
        break;
    }
}

void GameState::update(float /*deltaTime*/)
{
    // Full physics / AI will be implemented in Stage 3
}

void GameState::render(sf::RenderWindow& window)
{
    window.draw(m_background);
    window.draw(*m_placeholderText);
    window.draw(*m_hintText);
}
