# CPU Scheduling Simulator

A desktop application for simulating and visualizing classic CPU scheduling algorithms, built with **C++17** and **Qt 6 Widgets**. Add processes with their arrival time, burst time, and priority, choose a scheduling algorithm, and run the simulation to view an animated Gantt chart, a per-process results table, and summary statistics.

## Features

- **Process Management:** Add, edit, and delete processes (PID, arrival time, burst time, priority) with input validation (non-negative arrival times, burst time > 0, unique PIDs).
- **Five Scheduling Algorithms:** Choose from FCFS, SJF, SRTF, Round Robin, and Priority directly from the drop-down menu.
- **Configurable Time Quantum:** Set a custom time quantum when Round Robin is selected.
- **Animated Gantt Chart:** Includes Play, Pause, and Reset controls with playback speeds of `0.5x`, `1x`, `2x`, and `4x`. Idle CPU periods are rendered as distinct segments.
- **Results Table:** Displays each process's Completion Time, Turnaround Time, and Waiting Time.
- **Summary Cards:** Shows Total Processes, Average Waiting Time, Average Turnaround Time, and Total Execution Time.
- **Modern UI:** Custom theme, sidebar navigation, and styled dialogs.

## Implemented Scheduling Algorithms

| Algorithm | Type | Description |
| :--- | :--- | :--- |
| **FCFS** (First Come, First Served) | Non-preemptive | Runs processes strictly in order of arrival. |
| **SJF** (Shortest Job First) | Non-preemptive | Runs the arrived process with the shortest burst time. Ties go to the earlier arrival. |
| **SRTF** (Shortest Remaining Time First) | Preemptive | At each time unit, runs the process with the least remaining time. A newly arrived shorter job preempts the running one. |
| **Round Robin (RR)** | Preemptive | Time-shares the CPU by giving each ready process a fixed time slice (time quantum) in cyclic order. |
| **Priority** | Preemptive | At each time unit, runs the ready process with the lowest priority number (highest priority), preempting if a higher-priority process arrives. |

All algorithms implement the shared `SchedulingAlgorithm` interface (`schedule()` and `name()`), making it straightforward to extend the simulator with new algorithms.

## Technologies Used

- **C++17**
- **Qt 6** (`Core`, `Widgets`), version 6.5 or newer
- **CMake** 3.19 or newer

## Project Structure

```text
CPUSchedulingSimulator/
├── CMakeLists.txt               # CMake build configuration
├── main.cpp                     # Application entry point
├── core/                        # Data models
│   ├── Process.h                # Process data (arrival, burst, priority, results)
│   ├── GanttSegment.h           # Single Gantt chart segment (pid -1 = idle)
│   └── ScheduleResult.h/.cpp    # Scheduling output and average calculations
├── algorithms/                  # Scheduling logic
│   ├── SchedulingAlgorithm.h    # Abstract base interface
│   ├── FCFSScheduler.h/.cpp
│   ├── SJFScheduler.h/.cpp
│   ├── SRTFScheduler.h/.cpp
│   ├── RoundRobinScheduler.h/.cpp
│   └── PriorityScheduler.h/.cpp
├── gui/                         # Qt Widgets user interface
│   ├── mainwindow.h/.cpp        # Main window, process table, controls
│   ├── Sidebar.h/.cpp           # Navigation sidebar
│   ├── StatCard.h/.cpp          # Summary statistic cards
│   ├── GanttChartWidget.h/.cpp  # Custom-painted animated Gantt chart
│   ├── GanttChartPanel.h/.cpp   # Gantt chart + playback controls
│   ├── ProcessDialog.h/.cpp     # Add / edit process dialog
│   └── Theme.h/.cpp             # Colors and stylesheet
└── original_sources_for_claude/ # Standalone header-only reference per algorithm
    ├── FCFS.h                   # (not compiled into the app; same logic as
    ├── SJF.h                    #  algorithms/, each in its own namespace)
    ├── SRTF.h
    ├── RoundRobin.h
    └── Priority.h
