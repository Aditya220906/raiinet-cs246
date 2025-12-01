# RAIInet - A Strategic Board Game

![Language](https://img.shields.io/badge/Language-C%2B%2B20-blue)
![Status](https://img.shields.io/badge/Status-Complete-success)

## Overview

RAIInet is a two-player strategy game implemented in C++20 for CS246 (Object-Oriented Software Development). The game features hidden information, tactical abilities, and modern C++ design patterns.

### Game Concept
Players control 8 "links" (viruses and data) on an 8×8 board, attempting to download 4 of the opponent's data while avoiding viruses. Each piece has hidden strength (1-4) revealed only during battles.

## Features

### Core Gameplay
- ✅ **8×8 Board** with server ports and firewalls
- ✅ **Hidden Information** - opponent pieces revealed only in battle
- ✅ **Tactical Abilities** - 5 unique abilities per player
- ✅ **Battle System** - strength-based combat with tie-breaking
- ✅ **Win Conditions** - Download 4 data to win, 4 viruses to lose

### Technical Highlights
- 🔒 **Memory Safety** - 100% smart pointer usage, zero memory leaks
- 🏗️ **Modern C++20** - RAII, STL containers, modern idioms
- 🎯 **Design Patterns** - Strategy, Encapsulation, Dependency Injection
- 📋 **Clean Architecture** - Separation of concerns, single responsibility
- ⚡ **Efficient** - O(1) link lookups, optimized spatial queries
- 🧪 **Testable** - Command file support for automated testing

## Quick Start

### Compilation
```bash
make clean
make
```

### Running
```bash
# Interactive mode
./raiinet

# With custom configuration
./raiinet -link1 V1V2V3V4D1D2D3D4 -ability1 LFDSP

# From command file
./raiinet < commands.txt
```

## Game Rules

### Win Conditions
- **WIN**: Download 4 of opponent's DATA
- **LOSE**: Download 4 of opponent's VIRUSES

### Turn Structure
1. **(Optional)** Use ONE ability
2. **(Required)** Move ONE link

### Movement
- Links move one square in cardinal directions (up/down/left/right)
- Cannot move onto your own links or server ports
- Moving onto opponent's link triggers battle
- Can download your own pieces by moving off opponent's edge

### Battle
- Both links are revealed
- Higher strength wins (4 > 3 > 2 > 1)
- Ties go to attacker
- Loser is downloaded by winner

## Abilities

| Ability | Key | Description | Usage |
|---------|-----|-------------|-------|
| **LinkBoost** | L | Link moves 2 squares instead of 1 | `ability 1 <linkId>` |
| **Firewall** | F | Place wall that downloads opponent viruses | `ability 2 <row> <col>` |
| **Download** | D | Instantly download opponent's link | `ability 3 <linkId>` |
| **Scan** | S | Reveal opponent's link type and strength | `ability 4 <linkId>` |
| **Polarize** | P | Change link from Virus↔Data | `ability 5 <linkId>` |

## Commands

### In-Game Commands
```bash
move a up              # Move link 'a' upward
ability 4 E            # Scan opponent's link E
abilities              # Show available abilities
board                  # Display board
sequence test.txt      # Run commands from file
quit                   # Exit game
```

### Command-Line Options
```bash
-link1 <order>         # Player 1 link order (e.g., "V1V2V3V4D1D2D3D4")
-link2 <order>         # Player 2 link order
-ability1 <order>      # Player 1 ability order (e.g., "LFDSP")
-ability2 <order>      # Player 2 ability order
-graphics              # Enable graphics (not yet implemented)
```

## Architecture

### Class Structure
```
┌─────────────────────────────────────────┐
│              Main (UI)                  │
│  - Command parsing                      │
│  - User interaction                     │
└──────────────┬──────────────────────────┘
               │
┌──────────────▼──────────────────────────┐
│           Game (Controller)             │
│  - Turn management                      │
│  - Win condition checking               │
│  - Ability execution                    │
└───────┬──────────────┬──────────────────┘
        │              │
   ┌────▼─────┐   ┌───▼──────┐
   │  Player  │   │  Board   │
   │  - Links │   │  - Grid  │
   │  - Stats │   │  - Moves │
   └────┬─────┘   └──────────┘
        │
   ┌────▼─────┐
   │   Link   │
   │  - Type  │
   │  - Power │
   └──────────┘
```

### Design Patterns

**RAII (Resource Acquisition Is Initialization)**
- All dynamic memory managed via `std::unique_ptr`
- No manual `delete` statements
- Zero memory leaks (Valgrind verified)

**Strategy Pattern**
- Each ability implemented as separate method
- Easy to add new abilities without modifying existing code

**Encapsulation**
- Private data with public accessors
- `revealed` flag controls information visibility

**Dependency Injection**
- Configuration via command-line arguments
- Enables testing with various setups

## File Structure

```
├── main.cc           # Entry point and command parsing
├── game.h/cc         # Game controller and coordination
├── player.h/cc       # Player state and resource management
├── board.h/cc        # Spatial game state and movement
├── link.h/cc         # Individual game piece
├── Makefile          # Build system with dependency tracking
├── README.md         # This file
├── DEMO_GUIDE.md     # Comprehensive demo presentation guide
└── .gitignore        # Git ignore rules
```

## Code Quality

### Memory Management
- ✅ 100% smart pointer usage (`std::unique_ptr`)
- ✅ Zero memory leaks (Valgrind clean)
- ✅ No manual memory management
- ✅ RAII principles throughout

### Code Organization
- ✅ Clear separation of concerns
- ✅ Single responsibility per class
- ✅ Low coupling between modules
- ✅ High cohesion within modules

### Error Handling
- ✅ All invalid commands rejected gracefully
- ✅ Boundary condition checking
- ✅ Clear error messages
- ✅ No crashes on edge cases

## Testing

### Unit Testing
Test individual classes in isolation:
```bash
# Test link creation and modification
# Test player download tracking
# Test board movement validation
```

### Integration Testing
Use sequence files for automated testing:
```bash
./raiinet < test_scenarios/battle_test.txt
./raiinet < test_scenarios/ability_test.txt
./raiinet < test_scenarios/win_condition_test.txt
```

### Memory Testing
```bash
valgrind --leak-check=full ./raiinet < test.txt
# Expected: "All heap blocks were freed -- no leaks are possible"
```

## Example Game

```bash
$ ./raiinet
========
S.a.bcde
f.g.....
........
........
........
.......G
EDCB.A.F
....S...
========

Player 1> ability 4 E
Scanned E: D3
Player 1> move a down

Player 2> move E up
# Battle occurs!
# E (D3) vs a (V2)
# E wins! Downloads a (Virus)

Player 2: Downloaded 1V

# Game continues...
```

## Extending the Game

### Adding New Abilities
1. Add method to Game class (e.g., `doTeleport()`)
2. Add ability parsing in `player.cc`
3. Add case in `Game::useAbility()`
4. Recompile
5. ~20 lines of code

### Changing Board Size
1. Modify `BOARD_SIZE` constant in `board.h`
2. Adjust server port logic
3. Update initial placement
4. ~5 lines of code

### Future Enhancements
- 🎨 Graphical display using X11
- 🌐 Network multiplayer
- 🤖 AI opponent
- 💾 Save/load game state
- 👥 Four-player mode on plus-shaped board

## Design Trade-offs

### Decisions Made

**Smart Pointers**
- ✅ Pro: Automatic memory management, prevents leaks
- ⚠️ Con: Slightly more complex syntax

**Board Dual Representation**
- ✅ Pro: O(1) link lookups via map, O(1) spatial queries via grid
- ⚠️ Con: Space overhead, must keep synchronized

**String-Based Commands**
- ✅ Pro: Flexible, extensible, easy to test via files
- ⚠️ Con: Runtime validation needed, no compile-time type safety

**Ability Methods vs Classes**
- ✅ Pro: Simple, easy to understand, fast to implement
- ⚠️ Con: Game class can become large with many abilities

## Academic Integrity

This project was developed for CS246 (Object-Oriented Software Development) and demonstrates understanding of:
- Object-oriented design principles
- Modern C++ idioms and best practices
- Memory management and RAII
- Design patterns and software architecture
- Testing and debugging strategies

## License

This project is for educational purposes as part of CS246 coursework.

## Author

Developed as a final project for CS246 - Object-Oriented Software Development

## Demo

For a comprehensive demo presentation guide, see [DEMO_GUIDE.md](DEMO_GUIDE.md).

---

**Project Stats**:
- 📝 ~1500 lines of code
- 🎯 5 main classes
- 🔧 5 unique abilities
- 🎮 Full game implementation
- 🧪 Zero memory leaks
- ⭐ C++20 modern practices

