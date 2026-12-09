#pragma once

// ============================================================
//  Constants.h
//  Centralized game-wide constants.
//  Change values here to affect the whole project.
// ============================================================

namespace Constants
{
    // --- Window ---
    constexpr unsigned int WINDOW_WIDTH   = 1280u;
    constexpr unsigned int WINDOW_HEIGHT  = 720u;
    constexpr unsigned int FRAMERATE_CAP  = 60u;
    constexpr const char*  WINDOW_TITLE   = "Forest Stickman";

    // --- Level progression ---
    constexpr int TOTAL_LEVELS = 8;

    // --- Asset paths (relative to executable) ---
    constexpr const char* FONT_PATH = "assets/fonts/Boucissu.ttf";

    // --- Physics (used in Stage 3+) ---
    constexpr float GRAVITY        = 900.f;   // px/s²
    constexpr float MAX_FALL_SPEED = 700.f;   // px/s
}
