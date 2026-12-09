// ============================================================
//  LevelSelectState.cpp
// ============================================================

#include "LevelSelectState.h"
#include "Game.h"
#include "GameState.h"
#include "MainMenuState.h"
#include "Constants.h"

// ─────────────────────────────────────────────────────────────
//  Helper: centre text
// ─────────────────────────────────────────────────────────────
static void centreText(sf::Text& text, float x, float y)
{
    const auto b = text.getLocalBounds();
    text.setOrigin({ b.position.x + b.size.x / 2.f,
                     b.position.y + b.size.y / 2.f });
    text.setPosition({ x, y });
}

// ─────────────────────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────────────────────
LevelSelectState::LevelSelectState(Game& game)
    : State(game)
{
    // ── Font ─────────────────────────────────────────────────
    if (!m_font.openFromFile(Constants::FONT_PATH))
        m_font.openFromFile("Boucissu.ttf");

    // ── Background ───────────────────────────────────────────
    m_background.setSize({
        static_cast<float>(Constants::WINDOW_WIDTH),
        static_cast<float>(Constants::WINDOW_HEIGHT)
    });
    m_background.setFillColor(sf::Color(8, 20, 8));

    // ── Title ─────────────────────────────────────────────────
    m_titleText = std::make_unique<sf::Text>(m_font, "Select Level", 58u);
    m_titleText->setFillColor(sf::Color(180, 255, 130));
    m_titleText->setOutlineColor(sf::Color(20, 70, 20));
    m_titleText->setOutlineThickness(3.f);
    centreText(*m_titleText,
               Constants::WINDOW_WIDTH / 2.f, 80.f);

    // ── Hint ─────────────────────────────────────────────────
    m_hintText = std::make_unique<sf::Text>(
        m_font, "Arrow keys: navigate   Enter: play   Esc: back", 22u);
    m_hintText->setFillColor(sf::Color(120, 120, 120));
    centreText(*m_hintText,
               Constants::WINDOW_WIDTH  / 2.f,
               static_cast<float>(Constants::WINDOW_HEIGHT) - 35.f);

    buildGrid();

    // Pre-select the last unlocked level so the cursor lands
    // somewhere meaningful right away
    m_selectedIndex = game.unlockedLevels - 1;
}

// ─────────────────────────────────────────────────────────────
//  Grid builder
// ─────────────────────────────────────────────────────────────
void LevelSelectState::buildGrid()
{
    constexpr float BTN_W   = 160.f;
    constexpr float BTN_H   = 110.f;
    constexpr float PAD     = 28.f;

    const float totalW = LEVELS_PER_ROW * BTN_W + (LEVELS_PER_ROW - 1) * PAD;
    const float startX = (Constants::WINDOW_WIDTH  - totalW) / 2.f;
    const float startY = 180.f;

    m_buttons.clear();
    m_buttons.reserve(Constants::TOTAL_LEVELS);

    for (int i = 0; i < Constants::TOTAL_LEVELS; ++i)
    {
        LevelButton btn;
        btn.unlocked = (i < m_game.unlockedLevels);

        const int col = i % LEVELS_PER_ROW;
        const int row = i / LEVELS_PER_ROW;
        const float x = startX + col * (BTN_W + PAD);
        const float y = startY + row * (BTN_H + PAD);

        // ── Shape
        btn.shape.setSize({ BTN_W, BTN_H });
        btn.shape.setPosition({ x, y });
        btn.shape.setOutlineThickness(3.f);

        if (btn.unlocked)
        {
            btn.shape.setFillColor(sf::Color(25, 70, 25));
            btn.shape.setOutlineColor(sf::Color(80, 180, 80));
        }
        else
        {
            btn.shape.setFillColor(sf::Color(35, 35, 35));
            btn.shape.setOutlineColor(sf::Color(70, 70, 70));
        }

        // ── Label: number if unlocked, padlock symbol if not
        const std::string labelStr = btn.unlocked
            ? std::to_string(i + 1)
            : "X"; // Replace with a padlock sprite in Stage 2

        btn.label = std::make_unique<sf::Text>(m_font, labelStr, 38u);
        btn.label->setFillColor(btn.unlocked
            ? sf::Color(230, 255, 200)
            : sf::Color(90, 90, 90));

        const auto lb = btn.label->getLocalBounds();
        btn.label->setOrigin({ lb.position.x + lb.size.x / 2.f,
                               lb.position.y + lb.size.y / 2.f });
        btn.label->setPosition({ x + BTN_W / 2.f, y + BTN_H / 2.f });

        m_buttons.push_back(std::move(btn));
    }
}

// ─────────────────────────────────────────────────────────────
//  State interface
// ─────────────────────────────────────────────────────────────
void LevelSelectState::handleEvent(const sf::Event& event)
{
    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (!key) return;

    switch (key->code)
    {
    case sf::Keyboard::Key::Left:
    case sf::Keyboard::Key::A:
        if (m_selectedIndex > 0) --m_selectedIndex;
        break;

    case sf::Keyboard::Key::Right:
    case sf::Keyboard::Key::D:
        if (m_selectedIndex < Constants::TOTAL_LEVELS - 1)
            ++m_selectedIndex;
        break;

    case sf::Keyboard::Key::Up:
    case sf::Keyboard::Key::W:
        if (m_selectedIndex >= LEVELS_PER_ROW)
            m_selectedIndex -= LEVELS_PER_ROW;
        break;

    case sf::Keyboard::Key::Down:
    case sf::Keyboard::Key::S:
        if (m_selectedIndex + LEVELS_PER_ROW < Constants::TOTAL_LEVELS)
            m_selectedIndex += LEVELS_PER_ROW;
        break;

    case sf::Keyboard::Key::Enter:
    case sf::Keyboard::Key::Space:
        if (m_buttons[m_selectedIndex].unlocked)
        {
            m_game.currentLevel = m_selectedIndex + 1;
            m_game.changeState(std::make_unique<GameState>(m_game));
        }
        break;

    case sf::Keyboard::Key::Escape:
    case sf::Keyboard::Key::Backspace:
        m_game.changeState(std::make_unique<MainMenuState>(m_game));
        break;

    default:
        break;
    }
}

void LevelSelectState::update(float /*deltaTime*/)
{
    // Refresh button visuals to reflect cursor position
    for (int i = 0; i < static_cast<int>(m_buttons.size()); ++i)
    {
        auto& btn      = m_buttons[i];
        const bool sel = (i == m_selectedIndex);

        if (btn.unlocked)
        {
            btn.shape.setFillColor(sel
                ? sf::Color(50, 120, 50)
                : sf::Color(25, 70, 25));
            btn.shape.setOutlineColor(sel
                ? sf::Color(255, 255, 80)
                : sf::Color(80, 180, 80));
            btn.shape.setOutlineThickness(sel ? 5.f : 3.f);
        }
        else
        {
            btn.shape.setOutlineColor(sel
                ? sf::Color(140, 140, 50)
                : sf::Color(70, 70, 70));
            btn.shape.setOutlineThickness(sel ? 5.f : 3.f);
        }
    }
}

void LevelSelectState::render(sf::RenderWindow& window)
{
    window.draw(m_background);
    window.draw(*m_titleText);

    for (const auto& btn : m_buttons)
    {
        window.draw(btn.shape);
        window.draw(*btn.label);
    }

    window.draw(*m_hintText);
}
