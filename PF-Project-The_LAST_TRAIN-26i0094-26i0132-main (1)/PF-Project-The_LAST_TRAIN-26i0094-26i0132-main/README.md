The Last Train - Programming Fundamentals Project (Procedural / No Structs)
CS-1002: Programming Fundamentals (AI & DS)

Architecture Overview
This project strictly follows primitive procedural programming concepts:

No Structs / No OOP: All variables, game statuses, inventory, and building rooms are stored in primitive types (int, char, bool) and multi-dimensional parallel arrays.
include/: Modular C++ header definitions (config.h, state.h, level.h, simulator.h, physics.h, switches.h, logger.h, util.h, viewer_iface.h).
src/core/: Modular implementation files.
data/: Building map (building.txt), configuration (initial-state.txt), and input test file (test_win_inputs.txt).
out/: Runtime save states (savegame.txt) and session summary reports (game_summary.txt). A completed sample run is included.
docs/: Architecture diagram (Project_Diagram.jpg), game flowchart (Flowchart.png), and console screenshot (ConsoleUI.png).

Build Instructions (g++ C++17)
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train

On Windows the program is last_train.exe. CMake also works: cmake -B build && cmake --build build

Running the Simulation
Run the program from the project folder so it can find data/ and out/.
1. Choose 1 for a new game and pick a starting room on Floor 1.
2. Each turn, choose an action from the menu (move, lift, inspect, pick up, use item, open cabinet, map, objectives, save, load, quit).
3. The game ends on victory, when Energy or Time reaches 0, or when you quit.
4. The final report is written to out/game_summary.txt. Saving (option 9) writes out/savegame.txt.

Verifying Deterministic Output
data/test_win_inputs.txt holds every menu choice for a full 520/520 victory, with a save part-way through. Run it twice and compare the output files; they are identical.

Linux / macOS:
./last_train < data/test_win_inputs.txt
cp out/game_summary.txt run1.txt
./last_train < data/test_win_inputs.txt
cmp out/game_summary.txt run1.txt && echo "identical"

Windows (Command Prompt):
last_train.exe < data\test_win_inputs.txt
copy out\game_summary.txt run1.txt
last_train.exe < data\test_win_inputs.txt
fc out\game_summary.txt run1.txt
