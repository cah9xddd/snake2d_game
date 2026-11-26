# Snake2D_Game

Snake game in neon style, with 2 types of food:
* **Normal food** : Increasing your snake size.
* **Reverse food** : Swapping the head and tail of a snake to reverse its direction of movement.

<img src="misc/gameplay.gif"/>

## Controls
* **Arrows / WASD** : move
* **F1** : restart
* **Esc** : back to main menu / quit

## You will need
* [xmake](https://xmake.io/#/guide/installation)
* A C++20 compiler (MSVC, clang or gcc)

xmake downloads and builds the dependencies (SDL2, SDL2_image, Dear ImGui) by itself on the first build.

## Build and run
```bash
git clone https://github.com/cah9xddd/snake2d_game.git
cd snake2d_game
xmake          # builds in release mode, answer "y" when asked to install packages
xmake run
```

Debug build: `xmake f -m debug && xmake`.

Visual Studio solution: `xmake project -k vsxmake`, then open the generated `.sln` from the `vsxmake2022` folder.
`compile_commands.json` for clangd / VS Code: `xmake project -k compile_commands`.
