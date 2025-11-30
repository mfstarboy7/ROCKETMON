# 🚀 ROCKETMON

**ROCKETMON** is a rocket status monitoring simulation built with **C** and **GTK4**. It provides a retro-style dashboard that logs system events, simulates sensor checks, and manages dynamic data storage for mission logs.

> *Note: This project demonstrates GUI development in C using GTK4, dynamic memory allocation (malloc/realloc), and modular code structure.*

## 🎮 Project Overview
The application simulates a live data feed from a rocket launch vehicle. It automatically generates status messages (like "FUEL LEVEL 80" or "ALL SENSORS OK") and allows the operator to manually trigger system checks.

### Key Features
* **Real-Time Monitoring:** a 7-second timer automatically simulates random rocket events and updates the display.
* **Interactive Control Panel:**
    * **CHECK SENSORS:** Triggers specific sensor diagnostics.
    * **PERFORM SYS CHK:** Runs a full suite of system checks (Fuel, Engine, Sensors).
    * **TRANSMIT ALL MSGS:** Dumps the entire mission log to the display.
    * **PRINT LAST 10 MSG:** Filters and displays only the most recent events.
* **Dynamic Data Storage:** Uses `calloc` and `realloc` to efficiently manage a growing log of mission events in memory.
* **Custom UI Styling:** Features a "Terminal" aesthetic (Green text on Black background) using an external `styles.css` file.

## 🛠️ Tech Stack
* **Language:** C (Standard C17)
* **GUI Framework:** GTK4
* **Build System:** Makefile (MinGW/GCC)
* **Platform:** Windows (via MSYS2/MinGW64)

## 📂 File Structure
├── .vscode/ # VS Code configuration (Tasks/Launch) 
├── build/ # Compiled object files and executable 
├── rocketmon.c # Main application logic and GUI setup 
├── rocketsim.c # Simulation logic (returns status codes)
├── rocketsim.h # Header file for simulation functions
├── styles.css # CSS styling for the GTK interface 
├── Makefile # Build script
└── README.md

# Project documentation
## ⚙️ Installation & Build

### Prerequisites
You need a C compiler and the GTK4 development libraries. On Windows, the recommended environment is **MSYS2 MinGW64**.

1.  **Install MSYS2** and run the following in the MSYS2 terminal to install dependencies:
    ```bash
    pacman -S mingw-w64-x86_64-gtk4 mingw-w64-x86_64-toolchain
    ```

### Building the Project
1.  **Clone the repository:**
    ```bash
    git clone [https://github.com/mfstarboy7/ROCKETMON.git](https://github.com/mfstarboy7/ROCKETMON.git)
    cd ROCKETMON
    ```

2.  **Compile using Make:**
    ```bash
    make
    ```
    *This will compile `rocketmon.c` and `rocketsim.c`, link them with GTK4 libraries, and generate `build/rocketmon.exe`.*

3.  **Run the Application:**
    ```bash
    ./build/rocketmon.exe
    ```

## 🧠 How It Works
* **Simulation:** `rocketsim.c` contains functions like `rocket_check_fuel()` that return integer status codes.
* **Translation:** `rocketmon.c` maps these codes to string messages (e.g., code `7` -> "FEL80FUEL LEVEL 80").
* **Memory Management:** The `save_formatted_message` function checks if the current log storage is full and uses `realloc` to expand the buffer by 20 slots (`STORAGE_INCREMENT`) at a time, preventing overflows while optimizing memory usage.
* **Event Loop:** The GTK main loop handles button clicks, while `g_timeout_add` triggers the background simulation timer.

## 👤 Author
**Zahaan Mohammed**
* **GitHub:** [mfstarboy7](https://github.com/mfstarboy7)
* **LinkedIn:** [Zahaan Mohammed](https://linkedin.com/in/zahaanmohammed8)

## 📜 License
This project is open-source and available for educational purposes.
