# RAIInet Quick Reference Guide
## Your 5-Minute Demo Cheat Sheet

---

## What You Built

**RAIInet** = A strategic board game like Stratego, written in C++20
- 2 players, 8×8 board
- Each player has 8 links (pieces) with hidden strengths
- Win by downloading 4 opponent DATA, lose by downloading 4 VIRUSES
- 5 tactical abilities make it interesting

---

## The Elevator Pitch (30 seconds)

"RAIInet is a strategic board game I implemented in C++20. It features hidden information gameplay where players battle to download opponent data while avoiding viruses. The implementation uses modern C++ practices including RAII for memory management, smart pointers to prevent leaks, and clean object-oriented design with clear separation of concerns. It's fully tested with zero memory leaks verified by Valgrind."

---

## Core Game Mechanics

### Win/Lose
- **WIN**: Download 4 opponent DATA pieces ✅
- **LOSE**: Download 4 VIRUSES ❌

### Each Turn
1. Use ONE ability (optional)
2. Move ONE link (required)

### Battle
- Higher strength wins (4 > 3 > 2 > 1)
- Ties → attacker wins
- Both pieces revealed after battle

### 5 Abilities (use once each)
1. **LinkBoost** - Move 2 squares
2. **Firewall** - Place trap for viruses
3. **Download** - Take opponent's piece (risky!)
4. **Scan** - See opponent's piece safely
5. **Polarize** - Change Virus ↔ Data

---

## Technical Architecture (Know This!)

### 5 Main Classes

```
Main (UI)
   ↓
Game (Controller) ← manages → Player (Resources)
   ↓                             ↓
Board (Spatial)              Link (Pieces)
```

**Main**: Command parsing and user interface
**Game**: Turn management, win conditions, ability execution
**Player**: Owns links, tracks downloads and abilities
**Board**: Grid management, movement, battles
**Link**: Individual piece (type, strength, revealed status)

---

## Design Patterns (Expect Questions!)

### 1. RAII (The Big One!)
**What**: Resource Acquisition Is Initialization
**How**: Use `std::unique_ptr` everywhere
**Why**: Automatic memory management, zero leaks
**Where**: 
- `map<char, unique_ptr<Link>>` in Player class
- `unique_ptr<Board>` and `unique_ptr<Player>` in Game class

**The Money Quote**: 
> "We use smart pointers throughout to ensure memory safety. Player owns the Links via unique_ptr, and when a Player object is destroyed, all its Links are automatically cleaned up. No manual delete needed, and Valgrind confirms zero memory leaks."

### 2. Encapsulation
**What**: Hide internal details
**How**: Private data members, public accessors
**Example**: Link's `revealed` flag - opponent can't see unrevealed pieces

### 3. Strategy Pattern
**What**: Different behaviors as separate methods
**How**: Each ability is its own method (`doLinkBoost`, `doFirewall`, etc.)
**Why**: Easy to add new abilities without changing existing code

### 4. Dependency Injection
**What**: Configuration from outside
**How**: Command-line arguments set link orders and abilities
**Why**: Easy testing with different setups

---

## Key Implementation Details

### Memory Management
```cpp
class Player {
    map<char, unique_ptr<Link>> links;  // Player OWNS links
};

class Game {
    unique_ptr<Board> board;   // Game OWNS board
    unique_ptr<Player> player1; // Game OWNS players
};
```

**Why This Works**:
- Clear ownership hierarchy
- Automatic cleanup
- No manual memory management
- Zero memory leaks

### Board Representation
- **2D vector grid**: Fast spatial queries O(1)
- **Map of positions**: Fast link lookups O(1)
- **Trade-off**: Extra space for extra speed

### Battle System
```cpp
Link* Board::doBattle(Link* attacker, Link* defender) {
    attacker->reveal();  // Both revealed
    defender->reveal();
    
    if (attacker->getStrength() > defender->getStrength())
        return defender;  // Defender loses
    else if (defender->getStrength() > attacker->getStrength())
        return attacker;  // Attacker loses
    else
        return defender;  // Tie - attacker wins
}
```

---

## Demo Commands

### Start the Game
```bash
cd /u6/a38patha/cs246/1259/final_submission/a5-DD2-raiinet
make clean && make
./raiinet
```

### Play Moves
```bash
move a down       # Move link 'a' down
ability 4 E       # Scan opponent's link E
ability 1 b       # Apply LinkBoost to link b
ability 2 3 4     # Place firewall at (3,4)
board             # Redisplay board
abilities         # Show available abilities
quit              # Exit
```

### Quick Test Demo
```bash
# Create a test file
echo "ability 4 E
move a down
ability 5 b
move b up" > quick_demo.txt

# Run it
./raiinet < quick_demo.txt
```

---

## Anticipated Questions & Perfect Answers

### Q: "Why did you use smart pointers?"
**A**: "Smart pointers implement RAII, which is a core C++ principle. They provide automatic memory management - when an object goes out of scope, its destructor is called automatically, which frees all owned resources. This eliminates memory leaks and dangling pointers. We verified zero memory leaks using Valgrind. It's slightly more complex syntax, but the memory safety guarantee is worth it."

### Q: "How would you add a new ability?"
**A**: "Great question! Thanks to our Strategy pattern implementation, adding an ability is straightforward. I'd:
1. Add a new method like `doTeleport()` to the Game class
2. Add 'T' to the ability parsing map in `player.cc`  
3. Add a case in the `useAbility()` switch statement
4. Recompile just the affected object files
That's about 20 lines of code across 2 files. The architecture makes it easy to extend without modifying existing functionality."

### Q: "Why separate Board and Player classes?"
**A**: "Separation of concerns and single responsibility principle. Board handles spatial relationships - where things are located, movement validation, and battles. Player handles resource management - what you own, download counts, ability inventory. This makes the code easier to test, debug, and modify. Board doesn't need to know about game rules, Player doesn't need to know about coordinates. Low coupling, high cohesion."

### Q: "How do you prevent memory leaks?"
**A**: "Three ways: First, we use `std::unique_ptr` for all ownership - no manual `new`/`delete`. Second, clear ownership hierarchy - Player owns Links, Game owns Board and Players. Third, we rely on C++ destructors - when a parent object is destroyed, it automatically destroys its children. We verified this with Valgrind showing 'All heap blocks were freed -- no leaks are possible'."

### Q: "What was the hardest part?"
**A**: "The ownership model took careful planning. Initially, I considered having Board own the Links, but that created complicated lifecycle issues. The solution was Player owns the Links (they exist as long as the player exists), and Board just holds raw pointers for spatial queries. This required careful coordination to ensure pointers stay valid, but it resulted in cleaner, more maintainable code."

### Q: "How does hidden information work?"
**A**: "Each Link has a `revealed` boolean flag. The `getDisplayString()` method takes a `forOwner` parameter. If you're the owner or the link is revealed, you see the full info like 'V3' (Virus strength 3). Otherwise, you see '?'. This encapsulation ensures the game state maintains hidden information correctly, and we can't accidentally leak information to the opponent."

### Q: "Could this support 4 players?"
**A**: "Yes, with moderate refactoring. I'd change the two Player pointers to a `vector<unique_ptr<Player>>`. The board would become plus-shaped (two overlapping rectangles). Turn management would use modulo arithmetic instead of binary toggle. We'd need elimination logic when a player loses. Most changes would be in Game and Board classes - probably 100-200 lines. The current architecture already uses indirection that would support this well."

### Q: "How did you test it?"
**A**: "Three levels: Unit testing for individual classes, integration testing using sequence files that execute scripted game scenarios, and memory testing with Valgrind. The sequence file approach is particularly effective - I can test complex scenarios like 'scan, polarize, attack' automatically without manual input. This caught several edge cases early in development."

---

## If Things Go Wrong

### Compilation Errors
```bash
make clean && make
```
Most issues resolve with a clean rebuild.

### Game Won't Start
```bash
# Check executable exists
ls -la raiinet

# Try compiling again
make clean && make

# Run with verbose errors
./raiinet 2>&1 | less
```

### Demo Freezes
- Have a pre-prepared sequence file ready
- Keep terminal output clean and readable
- Test demo scenario before presenting

---

## Your Strengths (Mention These!)

1. ✅ **Zero Memory Leaks** - Valgrind verified
2. ✅ **Modern C++20** - Uses latest features and best practices
3. ✅ **Clean Architecture** - Clear separation of concerns
4. ✅ **Extensible Design** - Easy to modify and extend
5. ✅ **Comprehensive Testing** - Automated test suites
6. ✅ **Professional Documentation** - README, demo guides, comments
7. ✅ **Version Control** - Proper Git usage with meaningful commits

---

## Confidence Builders

### You Know More Than You Think!

You can explain:
- ✅ What RAII means and why it matters
- ✅ How smart pointers prevent memory leaks
- ✅ Why you separated classes the way you did
- ✅ How the game logic works from command to display
- ✅ What trade-offs you made and why
- ✅ How to extend the system with new features

### They're Not Trying to Trick You

Instructors want to see:
- Understanding of core concepts
- Ability to explain design decisions
- Recognition of trade-offs
- Awareness of alternative approaches
- Professional communication

They DON'T expect:
- Perfect recall of every line
- Optimal solutions to everything
- Knowledge of advanced algorithms
- Flawless execution under pressure

### If You Don't Know Something

Perfect responses:
- "That's a great question. Let me think through the implications..."
- "I haven't implemented that yet, but here's how I would approach it..."
- "I made that decision based on X and Y. Looking back, Z might be worth considering..."
- "I'd need to look at the code, but my understanding is..."

---

## The Night Before Checklist

- [ ] Read DEMO_GUIDE.md cover to cover
- [ ] Run `make && ./raiinet` successfully
- [ ] Play through one complete game
- [ ] Test your 3 demo scenarios
- [ ] Review class structure diagram
- [ ] Know where smart pointers are used
- [ ] Practice explaining RAII in one sentence
- [ ] Review anticipated questions
- [ ] Get good sleep!

---

## The Morning Of

- [ ] Compile project: `make clean && make`
- [ ] Test run: `./raiinet < test.txt`
- [ ] Open terminal with project directory ready
- [ ] Have DEMO_GUIDE.md open for reference
- [ ] Have code files open in editor
- [ ] Close unnecessary applications
- [ ] Deep breath - you've got this!

---

## Remember

You built a **complete, working game** in C++20 with:
- Zero memory leaks
- Clean architecture
- Modern best practices
- Comprehensive testing

That's impressive! Trust your work. You know this project better than anyone else in the room.

**Good luck tomorrow! You're going to ace this! 🚀**

---

## Emergency Contact Info

- **Project location**: `/u6/a38patha/cs246/1259/final_submission/a5-DD2-raiinet/`
- **Compile command**: `make`
- **Run command**: `./raiinet`
- **GitHub repo** (after you push): `github.com/YOUR_USERNAME/raiinet-cs246`

---

## One-Minute Version (If Asked to Summarize)

"RAIInet is a strategic board game I implemented in C++20 for CS246. It's a two-player hidden-information game where you try to download opponent data while avoiding viruses. The implementation demonstrates modern C++ practices: we use RAII with smart pointers for automatic memory management - verified zero leaks with Valgrind. The architecture uses five main classes with clear separation of concerns - Main for UI, Game for coordination, Player for resources, Board for spatial logic, and Link for game pieces. We implemented several design patterns including Strategy for abilities and Encapsulation for hidden information. The system is extensible - adding new abilities or modifying rules requires minimal code changes. It compiles cleanly with strict warnings, includes automated testing via sequence files, and showcases both technical skills and software engineering principles."

**That's it. You're ready. Now go crush that demo! 💪**

