# Gamer

SNAKE! Eat the food particles ( X ) to grow! Snake is a console game for Windows and Linux variants.

A C++ ncurses implementation of Snake: a linked-list body that grows as it eats, food particles spawned at random, and direction handling for the four arrow keys. Built with Code::Blocks (`src/Gamer.cbp`); the Windows path uses the bundled `include/Windows.h` shim, the Linux path runs on ncurses.

## Layout

| Path | Purpose |
|------|---------|
| `src/main.cpp` | Game loop and input |
| `src/BodySegment.cpp` | Linked-list snake body |
| `src/FoodParticle.cpp` | Food spawning |
| `src/wiggler.cpp` | Snake movement |
| `include/` | Headers + Windows shim |

## License

MIT — see [LICENSE](LICENSE).