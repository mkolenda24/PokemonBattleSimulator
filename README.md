# Pokemon Battle Simulator (C++ / SFML)

A turn-based Pokémon battle simulator built from the ground up in modern C++ and the SFML multimedia library. [cite_start]This project focuses on complex game logic, an event-driven battle engine, and a clean, object-oriented architecture[cite: 4, 8, 9].

---

## 🚀 Key Features

* [cite_start]**Full Authentication System:** Secure user registration (with regex validation [cite: 368-370]) and login system. [cite_start]All user data and saved teams are stored in persistent `.json` files [cite: 13, 417-420].
* [cite_start]**Intuitive Team Builder:** A visual interface for creating a 6-Pokémon team from a database of available monsters [cite: 64-65].
* [cite_start]**Persistent Team Management:** Ability to **Save** (up to 5) [cite: 71][cite_start], **Load**, and **Delete** custom teams tied to a user's profile [cite: 100-105].
* **Scalable AI Difficulty:** Three distinct AI modes (Easy, Medium, Hard). [cite_start]The AI's strategy evolves from random choices to evaluating move power and type effectiveness to select the optimal attack [cite: 7, 360-365].
* **Advanced Turn-Based Combat:** A complete battle engine featuring:
    * [cite_start]**Type Effectiveness:** Full implementation of the Pokémon type-chart (`std::map`) to calculate damage multipliers (e.g., "It's super effective!")[cite: 6, 321, 356].
    * [cite_start]**Status Effects:** Inflict and manage conditions like Poison, Paralyze, and Burn, which apply damage or skip turns at the end of a round[cite: 182, 281].
    * [cite_start]**Classic Action Menu:** A classic battle menu with options to **Fight**, switch **Pokémon**, or **Forfeit** [cite: 145-148].
    * [cite_start]**Attack Priority Algorithm:** A turn-order algorithm that first checks move `priority` and then compares Pokémon `speed` to determine who attacks first [cite: 175, 345-349].
    * [cite_start]**Critical Hits & Accuracy:** A damage formula that accounts for move accuracy, critical hit chance (1/16), and type effectiveness [cite: 351-357].

---

## 🎞️ Screenshots

### Application Flow

| [cite_start]Main Menu [cite: 43] | [cite_start]Team Selection [cite: 64] | [cite_start]Battle Screen [cite: 139] |
| :---: | :---: | :---: |
| ![Main Menu](screenshots/02-main-menu.png) | ![Team Selection](screenshots/03-team-select.png) | ![Battle Screen](screenshots/04-battle-screen.png) |

| [cite_start]Authentication [cite: 13] | [cite_start]Load/Delete Team [cite: 100] | [cite_start]Difficulty Select [cite: 124] |
| :---: | :---: | :---: |
| ![Auth Screen](screenshots/01-auth.png) | ![Load/Delete Team Screen](screenshots/04-load-team.png) | ![Difficulty Select](screenshots/05-difficulty.png) |

*(Pamiętaj, aby dodać folder `screenshots` z obrazami `01-auth.png`, `02-main-menu.png` itd. do repozytorium)*

---

## 🛠️ Architecture & Technical Details

This project was built using modern C++ principles and several key design patterns to create a scalable and maintainable application.

### 1. Finite State Machine (FSM)
[cite_start]The entire application is managed by a central Finite State Machine within the `Game` class [cite: 212, 331-333]. The main loop checks the `currentState` (e.g., `MainMenu`, `TeamSelection`, `Battle`) and delegates all `update`, `handleEvent`, and `draw` calls to the active state object. [cite_start]States are managed via `std::unique_ptr`, ensuring clean separation of concerns and easy transitions[cite: 216, 222].

### 2. Sequential Event Queue (Battle Engine)
The `Battle` class operates as a self-contained engine. [cite_start]To prevent simultaneous animations and ensure a clean, turn-based flow, it uses a **Sequential Event Queue** (`std::queue<BattleEvent>`) [cite: 236, 315-317].

* [cite_start]When a turn begins (`beginTurn()`), the game logic calculates the results of both moves based on priority and speed [cite: 251, 343-349].
* [cite_start]Instead of executing them instantly, it **queues** all necessary events (e.g., `ShowMessage`, `AnimateAttack`, `AnimateDamage`, `UpdateHP`, `CheckFaint`) [cite: 338-340].
* The `Battle::update()` loop processes only **one** event from the queue at a time, waiting for it to finish before starting the next. [cite_start]This ensures a clean, sequential, and easy-to-debug flow for complex battle interactions [cite: 248-250, 341].

### 3. Polymorphism & The Command Pattern
[cite_start]All Pokémon attacks are handled polymorphically using an abstract `Attack` base class[cite: 275, 375].
* [cite_start]`Attack` defines a pure virtual `execute()` method[cite: 278, 283].
* [cite_start]Concrete classes like `DamagingAttack` and `StatusEffectAttack` implement this method, calculating their specific logic [cite: 280-281].
* [cite_start]A `Pokemon` holds its moves in a `std::vector<std::unique_ptr<Attack>>`, allowing different attack types to be stored and called polymorphically [cite: 267, 307-311, 377].
* When an `Attack::execute()` is called, it calculates its result and uses a reference to the `Battle` object to **report** its effects (e.g., `battle.reportDamage(...)`). [cite_start]The `Battle` then adds the corresponding visual events to its queue [cite: 252-253, 284].

---

## 💻 Technologies & Libraries

* **Core:** **C++20**
* [cite_start]**Multimedia:** **[SFML](https://www.sfml-dev.org/)** (for graphics, windowing, audio, and event handling) [cite: 406-415].
* [cite_start]**Data:** **[nlohmann/json](https://github.com/nlohmann/json)** (for parsing the Pokémon/move database and handling user save files) [cite: 325-328, 417-420].

### Modern C++ Features Used
* [cite_start]**Smart Pointers (`<memory>`):** `std::unique_ptr` is used extensively to manage the lifecycle of game states (e.g., `Battle`, `MainMenu`) and polymorphic `Attack` objects, ensuring RAII and preventing memory leaks[cite: 222, 267, 312, 396].
* [cite_start]**Filesystem (`<filesystem>`):** Used to check for the existence of user save files (`saves/username.json`) during login and registration [cite: 400-401].
* [cite_start]**Regular Expressions (`<regex>`):** User input during registration is validated against the regex `^[a-zA-Z0-9_]{3,16}$` to ensure data integrity and prevent invalid data [cite: 368-370, 398].
* [cite_start]**Ranges (`<ranges>`):** `std::ranges::all_of` (C++20) is used for validating user input characters in a clean, declarative way [cite: 402-403].
* **Containers & Algorithms:** Heavy use of `std::vector`, `std::map` (for the type-chart), `std::queue` (for the battle system), and algorithms from `<algorithm>`.

---

## 📦 How to Build

This project was built with **Visual Studio 2022 (MSVC)**.

1.  **Clone the repository:**
    ```bash
    git clone [https://github.com/TWOJA_NAZWA/PokemonBattleSimulator.git](https://github.com/TWOJA_NAZWA/PokemonBattleSimulator.git)
    cd PokemonBattleSimulator
    ```
2.  **Get Dependencies:**
    * **SFML:** Download the appropriate 32-bit or 64-bit binaries for "Visual C++ 17 (2022)" from the [official SFML website](https://www.sfml-dev.org/download.php).
    * **nlohmann/json:** Download the `json.hpp` header file from the [official GitHub repo](https://github.com/nlohmann/json) and place it in a `vendor/` directory (lub dodaj do ścieżek include).

3.  **Configure Visual Studio:**
    * Open the solution file (`.sln`).
    * Open the project's **Properties**:
        * **C/C++ -> General -> Additional Include Directories:** Add the path to your SFML `include` folder.
        * **Linker -> General -> Additional Library Directories:** Add the path to your SFML `lib` folder.
        * **Linker -> Input -> Additional Dependencies:** Add the required SFML libraries (e.g., `sfml-graphics-d.lib`, `sfml-window-d.lib`, `sfml-system-d.lib` for Debug).

4.  **Build:** Build the solution (`F7` or `Build > Build Solution`).

5.  **Run:**
    * You must copy the SFML `.dll` files (e.g., `sfml-graphics-d-2.dll`) into the same directory as your final `.exe` (e.g., `x64/Debug/`).
    * Ensure the `assets/` folder (containing `data/`, `Fonts/`, `Images/`) is placed in the correct directory relative to the executable.
