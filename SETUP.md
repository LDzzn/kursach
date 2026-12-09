# Stage 1 — Setup Instructions (Visual Studio + SFML 3)

## How to check your SFML version
1. In Solution Explorer → right-click project → **Manage NuGet Packages**
   → find SFML and note the version number.
2. **OR** open `SFML/Config.hpp` and look for `SFML_VERSION_MAJOR`.

---

## Project folder structure

Place files exactly like this (relative to your .vcxproj):

```
YourProject/
├── src/
│   ├── main.cpp
│   ├── Constants.h
│   ├── State.h
│   ├── Game.h / Game.cpp
│   ├── MainMenuState.h / .cpp
│   ├── LevelSelectState.h / .cpp
│   ├── GameState.h / .cpp          ← stub, fills in Stage 3
│   ├── GameOverState.h / .cpp
│   └── VictoryState.h / .cpp
└── assets/
    └── fonts/
        └── Boucissu.ttf            ← copy the font file here
```

---

## Visual Studio settings

### C++ Standard
Project Properties → C/C++ → Language → **C++ Language Standard = ISO C++20**

### SFML 3 (NuGet, recommended)
1. Right-click project → Manage NuGet Packages → search **SFML**
2. Install **SFML** (version 3.x)

### SFML 3 (manual)
1. Project Properties → VC++ Directories:
   - Include: `$(SFML_ROOT)\include`
   - Library: `$(SFML_ROOT)\lib`
2. Linker → Input → Additional Dependencies (Debug):
   ```
   sfml-graphics-d.lib
   sfml-window-d.lib
   sfml-system-d.lib
   sfml-audio-d.lib
   ```
   (Remove `-d` suffix for Release configuration.)
3. Copy the SFML `.dll` files next to your `.exe`.

---

## Font asset
Copy `Boucissu.ttf` to:
```
<OutputDir>/assets/fonts/Boucissu.ttf
```
Where `<OutputDir>` is where your `.exe` is built (usually `x64/Debug/`).

**Tip:** In VS, add the font file to your project, then in its Properties set:
- **Build Action**: None
- **Copy to Output Directory**: Copy if newer

---

## Testing transitions (Stage 1 shortcuts)
| Key | Action |
|-----|--------|
| ↑ / ↓ | Navigate menu |
| Enter / Space | Confirm |
| Esc / Backspace | Back |
| **G** (in GameState) | Triggers GameOverState |
| **V** (in GameState) | Triggers VictoryState |

---

## What comes next
- **Stage 2**: AssetManager + Audio (music toggle, sound effects)
- **Stage 3**: Entity base class, Player physics, mushrooms, enemies
- **Stage 4**: Enemy AI (patrol / aggro / wander)
- **Stage 5**: Level parser (.txt files) + progression logic
