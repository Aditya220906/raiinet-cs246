# RAIInet Demo Presentation Guide

## What is RAIInet?

RAIInet is a **two-player strategic board game** similar to Stratego, implemented in C++20 as your CS246 final project. The name is a clever play on RAII (Resource Acquisition Is Initialization) - a core C++ memory management principle you implemented throughout.

### The Core Concept
Players control 8 "links" (game pieces) on an 8×8 board, trying to download 4 opponent data pieces while avoiding downloading 4 viruses. Each link has:
- **Type**: Virus or Data
- **Strength**: 1-4
- **Hidden identity**: Opponent can't see what pieces are until revealed in battle or by abilities

## How the Game Works

### Board Setup
- **8×8 grid** with rows numbered 0-7
- **Player 1** (lowercase a-h): Starts at rows 0-1 (top)
- **Player 2** (uppercase A-H): Starts at rows 6-7 (bottom)
- **Server Ports** (marked 'S'): Located at positions (0,3), (0,4) for Player 1 and (7,3), (7,4) for Player 2

### Win Conditions
- **WIN**: Download 4 of opponent's DATA pieces
- **LOSE**: Download 4 of opponent's VIRUS pieces

### Turn Structure
Each turn consists of:
1. **Optional**: Use ONE ability (if available)
2. **Required**: Move ONE link in a cardinal direction (up/down/left/right)

### Movement Rules
- Links move **one square** at a time (unless boosted)
- Cannot move onto your own links or server ports
- Can move onto opponent's links (triggers battle)
- Can move off the **opponent's edge** (downloads your own piece)
- Moving onto opponent's server port downloads your piece

### Battle System
When two links occupy the same square:
1. **Both links are revealed** to both players
2. **Higher strength wins** (4 beats 3, 3 beats 2, etc.)
3. **Ties go to the attacker** (moving player wins)
4. **Loser is downloaded** by the winner

## The Five Abilities

Each player has 5 abilities (used ONCE each per game):

### 1. LinkBoost (L)
- **Effect**: Selected link moves 2 squares instead of 1 on its next move
- **Usage**: `ability 1 <linkId>` (e.g., `ability 1 a`)
- **Strategy**: Jump over obstacles, reach opponent faster, escape danger

### 2. Firewall (F)
- **Effect**: Place a firewall on empty square; reveals and downloads opponent viruses that touch it
- **Usage**: `ability 2 <row> <col>` (e.g., `ability 2 3 4`)
- **Strategy**: Create defensive barriers, trap opponent viruses

### 3. Download (D)
- **Effect**: Instantly download opponent's link WITHOUT revealing it
- **Usage**: `ability 3 <linkId>` (e.g., `ability 3 E`)
- **Strategy**: Risky - could download data (good) or virus (bad)

### 4. Scan (S)
- **Effect**: Reveal opponent's link identity without downloading
- **Usage**: `ability 4 <linkId>` (e.g., `ability 4 E`)
- **Strategy**: Information gathering - know what you're attacking

### 5. Polarize (P)
- **Effect**: Change link type (Virus ↔ Data) keeping same strength
- **Usage**: `ability 5 <linkId>` (e.g., `ability 5 b`)
- **Strategy**: Turn opponent's data into virus, or save your virus from download

## Technical Implementation

### Object-Oriented Design (Key for Questions!)

#### Class Architecture
Your project uses **5 main classes** with clear responsibilities:

**1. Link Class** (`link.h/.cc`)
- **Purpose**: Represents individual game pieces
- **Key Data**: type (Virus/Data), strength (1-4), id (a-h/A-H), revealed status, owner
- **Design Principle**: **High cohesion** - only handles link properties, no game logic

**2. Player Class** (`player.h/.cc`)
- **Purpose**: Manages a player's resources
- **Key Data**: 
  - `map<char, unique_ptr<Link>>` - owns all links (SMART POINTERS!)
  - Downloads tracked (data/virus counts)
  - Ability inventory and usage tracking
- **Design Principle**: **Clear ownership** - Player OWNS links, Board only references them

**3. Board Class** (`board.h/.cc`)
- **Purpose**: Manages the spatial game state
- **Key Data**: 
  - 2D vector grid of Cells
  - Link positions map for O(1) lookup
  - Server port positions
- **Design Principle**: **Separation of concerns** - handles space, not game rules

**4. Game Class** (`game.h/.cc`)
- **Purpose**: Orchestrates gameplay and enforces rules
- **Key Functions**:
  - Turn management (switch between players)
  - Win condition checking
  - Ability execution
  - Battle resolution
- **Design Principle**: **Controller pattern** - coordinates between all other classes

**5. Main** (`main.cc`)
- **Purpose**: User interface and command parsing
- **Features**: Command-line arguments, file-based input, interactive mode
- **Design Principle**: **Separation of UI from logic** - pure I/O, zero game rules

### Design Patterns Used (Expect Questions!)

#### 1. **RAII (Resource Acquisition Is Initialization)**
- **What**: All dynamic memory managed through `std::unique_ptr`
- **Why**: Prevents memory leaks, no manual `delete` needed
- **Where**: 
  - Player owns Links: `map<char, unique_ptr<Link>>`
  - Game owns Board and Players: `unique_ptr<Board>`, `unique_ptr<Player>`
- **Bonus**: Eligible for 4 bonus marks!

#### 2. **Encapsulation**
- **What**: Private data with public accessors
- **Example**: Link's `revealed` flag hides information from opponent
- **Benefit**: Can change internal implementation without breaking code

#### 3. **Strategy Pattern** (for Abilities)
- **What**: Each ability is a separate method (`doLinkBoost`, `doFirewall`, etc.)
- **Why**: Easy to add new abilities without changing existing code
- **Trade-off**: Could be improved with polymorphic Ability classes (mentioned in design doc)

#### 4. **Dependency Injection**
- **What**: Configuration passed via command-line arguments
- **Example**: `-link1 V1V2V3V4D1D2D3D4` customizes starting setup
- **Benefit**: Easy testing with different configurations

### Memory Management (CRITICAL!)

**Smart Pointer Usage**:
- **Ownership**: `unique_ptr` for exclusive ownership (Player owns Links)
- **References**: Raw pointers for non-owning references (Board references Links)
- **No manual memory management**: Zero `delete` statements in entire codebase

**Verification**:
```bash
valgrind --leak-check=full ./raiinet < test.txt
# Result: "All heap blocks were freed -- no leaks are possible"
```

### Compilation System

**Makefile** uses modern C++ practices:
- **C++20 standard** (`-std=c++20`)
- **Strict warnings** (`-Wall -Werror`)
- **Dependency tracking** (`-MMD` generates `.d` files)
- **Automatic recompilation** when headers change

```bash
make clean    # Remove all compiled files
make          # Compile entire project
./raiinet     # Run the game
```

## Demo Scenarios

### Scenario 1: Basic Movement and Battle
```bash
# Player 1's turn
move a down    # Move link 'a' down one square
# Player 2's turn  
move E up      # Move link 'E' up
# Continue until links meet - battle happens automatically
```

### Scenario 2: Using Scan Ability
```bash
# Player 1's turn
ability 4 E    # Scan opponent's link E
# Output: "Scanned E: V3" (Virus strength 3)
move a down    # Then move
```

### Scenario 3: Strategic Firewall
```bash
# Player 1's turn
ability 2 3 3  # Place firewall at position (3,3)
move b down    # Move a link
# When opponent's virus touches firewall, it's revealed and downloaded!
```

### Scenario 4: Polarize Defense
```bash
# Player 2 realizes Player 1 is about to download their Data
ability 5 C    # Polarize C from Data to Virus
# Now if Player 1 downloads it, they get a virus instead!
```

### Scenario 5: LinkBoost Rush
```bash
# Player 1's turn
ability 1 a    # Apply LinkBoost to link 'a'
move a down    # Link 'a' moves TWO squares instead of one
# Surprise attack!
```

## Command Reference

### Game Commands
- `move <link> <direction>` - Move a link (e.g., `move a up`)
- `ability <N> [target]` - Use ability N (e.g., `ability 1 b`)
- `abilities` - Display all abilities and their status
- `board` - Redisplay the board
- `sequence <file>` - Execute commands from a file
- `quit` - Exit the game

### Command-Line Options
```bash
./raiinet -link1 V1D2V3D4V4D3V2D1 -link2 D1D2D3D4V1V2V3V4 -ability1 SFDLP
```
- `-link1 <order>` - Player 1's link arrangement
- `-link2 <order>` - Player 2's link arrangement  
- `-ability1 <order>` - Player 1's ability order
- `-ability2 <order>` - Player 2's ability order

## Expected Questions & Answers

### Design Questions

**Q: How does your code handle memory leaks?**
A: We use `std::unique_ptr` throughout for automatic memory management. Player class owns Links in a `map<char, unique_ptr<Link>>`, and Game owns Board/Players with `unique_ptr`. When objects go out of scope, destructors are automatically called. No manual `delete` anywhere. Verified with Valgrind showing zero leaks.

**Q: How would you add a new ability?**
A: 
1. Add method to Game class (e.g., `doTeleport`)
2. Add 'T' to ability parsing in `player.cc`
3. Add case in `Game::useAbility()` switch statement
4. Recompile `game.o` and `player.o`
5. ~20 lines changed, localized to 2 files

**Q: Why did you separate Board and Player classes?**
A: **Separation of concerns** - Board handles spatial relationships (where things are), Player handles resource management (what you own). This makes code easier to test and modify. Board doesn't need to know about downloads, Player doesn't need to know about coordinates.

**Q: What design patterns did you use?**
A:
1. **RAII** - Smart pointers for memory safety
2. **Encapsulation** - Private data with public interfaces
3. **Strategy Pattern** - Different ability implementations
4. **Dependency Injection** - Command-line configuration
5. **Separation of Concerns** - Each class has single responsibility

**Q: How would you support 4-player mode?**
A: 
1. Change `unique_ptr<Player> player1/2` to `vector<unique_ptr<Player>>`
2. Modify board to plus-shape (two overlapping rectangles)
3. Change turn logic from binary toggle to `(currentPlayer + 1) % 4`
4. Add elimination system when player loses
5. ~100-200 lines changed, mainly in `game.cc` and `board.cc`

**Q: How would you add dual displays (one per player)?**
A: Create a `Display` abstract class with `render()` method. Create `PlayerDisplay` subclass that shows full info for one player, partial for opponent. Game maintains two Display instances. This is the **Observer pattern** - displays update automatically when game state changes.

### Implementation Questions

**Q: How does battle resolution work?**
A: In `board.cc`, `doBattle()` method:
1. Reveals both links
2. Compares strengths
3. Returns pointer to losing link
4. Game class then downloads the loser and removes it from owner's collection
5. Ties favor the attacker (moving player)

**Q: How do you prevent cheating (seeing opponent's pieces)?**
A: Each Link has a `revealed` boolean. The `getDisplayString(bool forOwner)` method shows full info if `forOwner=true`, but shows "?" for unrevealed opponent links. Display code always passes correct ownership context.

**Q: How does LinkBoost work?**
A: Link has `linkBoost` flag set by `applyBoost()`. In `Board::moveLink()`, if link `hasBoost()`, we apply the direction twice instead of once. Boost is consumed after the move.

**Q: How do you track link positions?**
A: Board maintains `map<char, Position>` for O(1) lookups and a 2D grid for spatial queries. When links move, both are updated. This dual representation trades space for speed.

**Q: How do you parse commands?**
A: `main.cc` uses `std::istringstream` to tokenize input. First token is command name, remaining tokens are parameters. Switch statement dispatches to appropriate Game methods.

### Testing Questions

**Q: How did you test your game?**
A: 
1. **Unit testing**: Tested individual classes (Link, Player, Board) separately
2. **Integration testing**: Used sequence files to automate complex game scenarios
3. **Edge cases**: Tested invalid moves, boundary conditions, ability conflicts
4. **Memory testing**: Ran Valgrind to verify no leaks

**Q: Show me a test case**
A: Create `test.txt`:
```
ability 4 E
move a up
ability 5 E
move E down
```
Run: `./raiinet < test.txt`
This tests scanning, movement, polarization, and display updates.

## Demo Flow (30 Minutes)

### Introduction (3 min)
- "RAIInet is a strategic board game implemented in C++20"
- Show the board layout and explain win conditions
- Mention it uses modern C++ practices (RAII, smart pointers, OOP)

### Live Demo (10 min)
1. **Compile and run**: `make && ./raiinet`
2. **Show basic movement**: Move a few pieces
3. **Demonstrate battle**: Make pieces collide, show reveal mechanism
4. **Use abilities**: Show scan, then firewall, then polarize
5. **Show win condition**: Play until someone downloads 4 data/viruses

### Code Walkthrough (10 min)
1. **Show class structure**: Open `game.h`, `player.h`, `link.h` - explain relationships
2. **Highlight smart pointers**: Show `unique_ptr` usage in `player.h`
3. **Explain a complex function**: Walk through `Game::move()` in `game.cc`
4. **Show Makefile**: Explain dependency tracking

### Design Discussion (5 min)
- **Patterns used**: RAII, Strategy, Encapsulation
- **Extensibility**: How to add abilities or change board size
- **Trade-offs**: Why we chose certain designs

### Q&A (2 min)
- Be ready for questions about memory, design patterns, testing

## Key Talking Points

### What Makes This Project Good?

1. **Modern C++**: Uses C++20, smart pointers, STL containers
2. **Zero Memory Leaks**: Verified with Valgrind
3. **Clean Architecture**: Clear separation of concerns
4. **Extensible**: Easy to add abilities, change rules
5. **Well-Tested**: Sequence files enable automated testing
6. **Robust Error Handling**: Invalid commands rejected gracefully

### Challenges Overcome

1. **Ownership Model**: Deciding Player owns Links, Board references them
2. **Hidden Information**: Implementing reveal/hide mechanism correctly
3. **Battle Resolution**: Getting tie-breaking and download logic right
4. **Ability System**: Making abilities easy to add and test
5. **Smart Pointers**: Learning when to use unique_ptr vs raw pointers

### Future Enhancements

1. **Graphical Display**: Use X11 to create GUI
2. **Network Play**: Allow players on different machines
3. **AI Opponent**: Implement computer player
4. **More Abilities**: Add teleport, swap, clone, etc.
5. **Save/Load**: Serialize game state to file

## Confidence Boosters

### You Know This Better Than You Think!

**You understand**:
- ✅ OOP principles (encapsulation, inheritance, polymorphism)
- ✅ Memory management (RAII, smart pointers)
- ✅ Design patterns (Strategy, Dependency Injection)
- ✅ Game logic (movement, battles, abilities)
- ✅ Code organization (headers, compilation, Makefile)

**Practice saying**:
- "We used unique_ptr to ensure memory safety and prevent leaks"
- "The separation between Board and Player follows the Single Responsibility Principle"
- "Our architecture makes it easy to extend - adding abilities requires ~20 lines of code"
- "We verified correctness with both unit tests and integration tests using sequence files"

## Final Checklist Before Demo

- [ ] Code compiles with `make`
- [ ] Run `./raiinet` to ensure it starts
- [ ] Have 2-3 prepared test scenarios
- [ ] Know where smart pointers are used
- [ ] Can explain battle logic
- [ ] Understand all 5 abilities
- [ ] Have design document open for reference
- [ ] Practice one full game playthrough
- [ ] Know how to answer "Why did you design it this way?"

## Good Luck!

You've built a complete, working game with clean code and modern C++ practices. Trust your implementation - it demonstrates solid software engineering. Remember: **you don't need to know everything perfectly, just show you understand the core concepts and can explain your design decisions**.

The fact that your code compiles, runs, and has zero memory leaks already puts you ahead!

