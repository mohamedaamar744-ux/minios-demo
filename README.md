<div align="center">

# 🖥️ MiniOS

**A CPU scheduling simulator built with C++17 and Qt**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-6-41CD52?logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C?logo=cmake&logoColor=white)

### [▶️ Try the live demo](https://mohamedaamar744-ux.github.io/minios-demo/)

<img src="docs/screenshot.png" alt="MiniOS GUI" width="850">

</div>

---

## 📑 Contents
[Features](#-features) · [Scheduling](#-how-scheduling-works) · [Structure](#-project-structure) · [Design](#-class-design) · [Run](#-build-and-run) · [Team](#-team)

## ✨ Features
| Feature | Description |
|---|---|
| 🧠 Schedulers | Priority and Aging Priority, preemptive or non-preemptive |
| 🔄 Process states | NEW → READY → RUNNING → TERMINATED |
| ⏱️ Simulation | Run step by step, pause, resume and reset |
| 📊 Timeline | Execution history with context switches and preemptions |
| 💾 Memory | 1024 KB limit |
| ⚖️ Comparison | Compare two schedulers on the same workload |

## ⚙️ How scheduling works
- A **lower number means higher priority** (1 is highest).
- Ties go to the **earlier arrival time**, then the **smaller ID**.
- **Aging** raises the priority of processes that wait too long, to prevent starvation.

## 📂 Project structure
```text
MiniOS/
├── src/
│   ├── core/                # Simulation logic
│   │   ├── OperatingSystem  # Controls the simulation
│   │   ├── Process          # Process data and state
│   │   ├── ReadyQueue       # Processes waiting for the CPU
│   │   ├── Scheduler        # Base class for schedulers
│   │   ├── PriorityScheduler
│   │   ├── AgingPriorityScheduler
│   │   ├── GanttEntry       # Timeline records
│   │   ├── TimeSlice
│   │   └── Enums.h
│   ├── gui/                 # Qt interface
│   └── main.cpp             # Console program
├── docs/                    # Screenshot
├── .github/workflows/       # Publishes the web demo
└── CMakeLists.txt
```

## 🧩 Class design
```mermaid
classDiagram
    Scheduler <|-- PriorityScheduler
    PriorityScheduler <|-- AgingPriorityScheduler
    OperatingSystem --> Scheduler : uses
    OperatingSystem --> Process : manages
    OperatingSystem --> ReadyQueue : has
    ReadyQueue --> Process : holds
```

## 🚀 Build and run
**Requirements:** C++17 compiler, CMake 3.16+, and Qt 6 (or 5.15) for the GUI.

```bash
cmake -S . -B build
cmake --build build
./build/MiniOSGui    # GUI
./build/MiniOS       # Console
```

In **Qt Creator**: open `CMakeLists.txt`, build, then run `MiniOSGui`.

> **Note:** do not add `src/core` to the include path. On Windows, `Process.h` would clash with the system header `process.h`.

## 👥 Team
| Name | ID |
|---|---|
| Ahmed Samer Mahmoud Elmalky | 78250005 |
| Yara Mohamed Helmi | 78250328 |
| Hana Ahmed Abd Elmonem | 78250280 |
| Mohamed Ammar Mansour | 78250230 |
| Habiba Fadi Mohamed | 78250075 |
