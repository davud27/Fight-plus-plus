# CS3520 Final: 2D Platform Fighter

Dec 8, 2026 · @David Garcia

## Overview

A local two-player platform fighter in the style of Smash, written in C++ with raylib and demoed on Dec 15. Two rectangle characters fight on one stage: hits raise percent, higher percent means more knockback, and a player loses a stock when knocked past a blast zone. The last player with stocks wins.

## Scope

**In scope**

- **Core loop:** fixed-timestep game loop (input, update, draw) at 60 FPS
- **Movement:** run, jump, double jump, gravity, platform landing
- **Characters:** state machine (idle, run, jump, attack, hitstun) with 2–3 attacks each, defined by frame data (startup, active, recovery)
- **Combat:** attack hitboxes vs. player hurtboxes; a hit adds percent, applies percent-scaled knockback and hitstun
- **Rules:** stocks, blast zones, percent display, win screen, restart
- **Testing:** CxxTest tests for collision and knockback, clean Valgrind run, gcov coverage

**Out of scope**

Sprites, animation, sound (unless ahead), shields, grabs, ledges, AI opponents, menus beyond restart, online play.

## Course concepts in the code

| Course topic | Where it shows up |
| --- | --- |
| Classes, inheritance, polymorphism | `Attack` base class with a subclass per move overriding `virtual` methods |
| Enums and structs | `enum class State` for the state machine; `Vec2`, `Rect`, frame data structs |
| Operator overloading | `Vec2 + Vec2`, `Vec2 * float` for velocity and knockback |
| Smart pointers, memory | `std::unique_ptr` for players and hitboxes; Valgrind shows no leaks |
| STL containers and algorithms | `std::vector` of active hitboxes pruned with `erase`/`remove_if`; `std::unordered_map` for per-player key bindings |
| Templates (optional) | Generic `clamp` or a small object pool |
| Exceptions | Thrown when raylib or a config file fails to load |
| Unit testing | CxxTest tests for collision and the knockback formula |
| Debugging and analysis tools | gdb, Valgrind, gcov, easy\_profiler on the game loop |

## Setup and learning path

Install the tools and warm up on C++ tonight (about 2 hours), then learn each game concept on the day the checklist needs it.

### 1. Install tools (tonight)

```bash
sudo pacman -S base-devel cmake raylib gdb valgrind
```

- **raylib:** window, drawing, input. Keep the [raylib cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html) open all week.
- **CMake:** builds the project; a short `CMakeLists.txt` that finds raylib is enough.
- **gdb, Valgrind:** same tools as class.
- **CxxTest:** the version from class (AUR, or headers dropped into the project folder).

### 2. Warm-ups to shake off the rust (tonight, 1–2 hours)

Each is a tiny standalone program. If one feels shaky, reread that topic on [learncpp.com](https://www.learncpp.com) before moving on.

1. **Structs and operator overloading:** a `Vec2` with `+`, `-`, `* float` and `<<` for printing. You will reuse it in the game.
2. **Polymorphism and smart pointers:** a `Shape` base class with `virtual float area()`, two subclasses, stored in a `std::vector<std::unique_ptr<Shape>>` and looped over.
3. **enum class and switch:** a traffic light that cycles states on a timer. This is the state machine pattern in miniature.
4. **STL erase/remove\_if:** remove every even number from a `std::vector<int>`.
5. **raylib hello world:** a CMake project that opens a window and moves a rectangle with the arrow keys. If this runs, Day 1 is half done.

### 3. Game concepts, in order

| Day | Concept | Resource |
| --- | --- | --- |
| Tue 12/9 | Fixed-timestep game loop | [Fix Your Timestep! (Gaffer on Games)](https://gafferongames.com/post/fix_your_timestep/) |
| Tue 12/9 | Position, velocity, gravity per tick | Any short platformer physics tutorial |
| Wed 12/10 | AABB collision and pushing out of platforms | raylib `CheckCollisionRecs` |
| Wed 12/10 | State machines | [Game Programming Patterns: State](https://gameprogrammingpatterns.com/state.html) |
| Thu 12/11 | Frame data (startup, active, recovery) as a struct | Your own Smash knowledge |
| Thu 12/11 | Hitbox vs. hurtbox; one hit per attack | Same AABB check |
| Fri 12/12 | Knockback: start with `kb = base + percent * scaling`, then tune | Playtesting |
| Sun 12/14 | CxxTest runner generation and linking | Class unit testing demo files |

### 4. Testing and debugging (Sun 12/14)

- **CxxTest:** test the collision check and the knockback formula; keep them free of raylib so they run without a window.
- **Valgrind:** run a short match under `valgrind --leak-check=full` and save the clean output for the demo.
- **gcov:** run on the test build to show coverage of the game logic.
- **gdb:** for any crash during the week.

**Skip:** sprites, animation, audio, ECS architecture, networking.

## Daily checklist

One task per day; polish (hit pause, screen shake, sound) only if ahead. Confirm the due date in Canvas.

- [ ] **Tue 12/9:** raylib setup, fixed-timestep loop, `Vec2` with operators, one player with gravity, run and jump
- [ ] **Wed 12/10:** second player, platforms, `State` enum and state machine
- [ ] **Thu 12/11:** `Attack` class hierarchy, hitbox vector, hit detection
- [ ] **Fri 12/12:** percent, knockback formula, hitstun, blast zones, stocks
- [ ] **Sat 12/13:** 2–3 attacks per character, win screen, restart
- [ ] **Sun 12/14:** CxxTest tests, Valgrind clean run, gcov
- [ ] **Mon 12/15:** bug fixes, demo prep, list of where each course topic appears

## Demo plan

1. Two people play a full match (about 2 minutes).
2. Walk through the code using the course concepts table above.
3. Run the unit tests and show the clean Valgrind output.
