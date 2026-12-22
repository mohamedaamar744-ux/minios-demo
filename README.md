# MiniOS - console and GUI

## Requirements
A C++17 compiler, CMake 3.16+, and Qt 6 (or Qt 5.15) with Widgets.

## Windows 11, Qt 6.12.1 MinGW 64-bit (Qt Creator)
1. Extract the ZIP into a NEW folder. Do not copy it over the old one.
2. Delete any old `build` folder and `CMakeLists.txt.user`.
3. File > Open File or Project > select `CMakeLists.txt`.
4. Tick only "Desktop Qt 6.12.1 MinGW 64-bit" and press Configure Project.
5. Build > Build Project (builds both programs).
6. Click the computer icon above the Run button, choose `MiniOSGui`, then Run.
   For the console choose `MiniOS` and enable "Run in terminal" under Projects > Run.

## Run from a terminal
    cmake -S . -B build
    cmake --build build
    ./build/MiniOSGui        # console version: ./build/MiniOS
If Qt is not found, add -DCMAKE_PREFIX_PATH=<your Qt kit folder>.
With Visual Studio the programs are in build/Debug.
On Windows, to run the .exe outside Qt Creator: `windeployqt path\to\MiniOSGui.exe`.

## Connecting to your project
This folder is already your project with the GUI added. To use your own copy instead,
copy `gui/`, `CMakeLists.txt` and the new `OperatingSystem.h/.cpp` into it.

## What is in the GUI (Tickline design)
Desktop with application windows, dock, MiniOS menu, CPU and Ready Queue column, and the
Tickline history strip. Windows: System Overview, Process Manager, CPU Scheduling, Ready
Queue, CPU Monitor, Memory, Gantt Timeline, Simulation Control, Performance, System.

## Demo for the discussion
The program starts with a demo workload (6 processes, preemptive aging scheduler).
1. Control > Step five or six times: at tick 5, P5 preempts P1.
2. CPU Scheduling: why the last process was selected, and the aging changes.
3. Run all, then Gantt Timeline: idle time from tick 20 to 24.
4. Performance > Compare.
5. Processes > Add a 512 KB process to show the memory rule.
Edit and Remove need tick 0 (press Reset). System > New workload starts empty.

## Changes to the original code
Only OperatingSystem.h and OperatingSystem.cpp changed. Scheduling and aging logic did not.

| Change | Reason |
|---|---|
| Memory check counts all processes | Reset revives finished ones |
| addProcess / createScheduler overloads, selectSchedulerById | GUI passes values directly |
| compareSchedulers overload, computeMetrics, context switches | GUI needs the numbers |
| Const getters | GUI read access |
| Event log (getEvents) | Selection reasons, queue history, aging and preemption log |
| removeProcess, editProcess (tick 0 only, GUI only) | Requested; no console menu option was added |

## Fix for the 22 build errors
Cause: CMakeLists.txt added the project folder to the include path. Windows ignores
letter case, so MinGW's `pthread.h` included `Process.h` instead of `<process.h>`.

| File changed | Change and reason |
|---|---|
| CMakeLists.txt | Removed `target_include_directories` (the cause) |
| gui/ headers that include your classes | Use `"../Name.h"`, so no include path is needed |
| gui/Widgets.h | Includes `<QColor>` directly, as it uses it |

If you add the folder to an include path again (CMake, `-I` or a .pro file), the errors return.

## Testing report
Done on Linux (Qt 6.4.2): both targets build; automated clicks on the simulation buttons,
menu, windows and dialogs; add, edit, remove; preemption, idle time, aging events,
comparison, 200 reset cycles; AddressSanitizer and UBSan reported nothing; console output
identical to the original in three scripted sessions.
Done for Windows: all GUI files compile with MinGW (GCC 13) against Qt 6.12.1 headers,
and the console links to an .exe.
NOT done: linking or running the GUI on Windows, or running CMake with your Qt kit.

## Known limitations
- No throughput metric and no memory addresses: the backend has neither.
- No waiting/blocked state: the backend has four states.
- Windows are maximized when opened; minimize and close both hide them.
- The Desktop view shows icons only.
