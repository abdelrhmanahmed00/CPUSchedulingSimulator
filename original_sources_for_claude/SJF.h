// SJF.h — Shortest Job First (non-preemptive).
// Self-contained, header-only reference. Same logic as algorithms/SJFScheduler.cpp.
#ifndef REFERENCE_SJF_H
#define REFERENCE_SJF_H

#include <algorithm>
#include <cstddef>
#include <vector>

namespace sjf {

struct Process {
    int pid = 0;
    int arrivalTime = 0;
    int burstTime = 0;
    int priority = 0;

    int remainingTime = 0;
    int completionTime = 0;
    int turnaroundTime = 0;
    int waitingTime = 0;
};

struct GanttSegment {
    int pid = -1; // -1 = CPU idle
    int startTime = 0;
    int endTime = 0;
};

struct Result {
    std::vector<Process> processes;
    std::vector<GanttSegment> ganttChart;
    double avgWaitingTime = 0.0;
    double avgTurnaroundTime = 0.0;

    void computeAverages()
    {
        avgWaitingTime = avgTurnaroundTime = 0.0;
        if (processes.empty())
            return;
        for (const Process &p : processes) {
            avgWaitingTime += p.waitingTime;
            avgTurnaroundTime += p.turnaroundTime;
        }
        avgWaitingTime /= static_cast<double>(processes.size());
        avgTurnaroundTime /= static_cast<double>(processes.size());
    }
};

class SJFScheduler
{
public:
    static Result schedule(std::vector<Process> processes)
    {
        const std::size_t n = processes.size();
        std::vector<bool> finished(n, false);

        Result result;
        int currentTime = 0;
        std::size_t completed = 0;

        while (completed < n) {
            // Shortest burst among arrived jobs; ties go to the earlier arrival.
            int shortest = -1;
            for (std::size_t i = 0; i < n; ++i) {
                if (finished[i] || processes[i].arrivalTime > currentTime)
                    continue;
                if (shortest == -1) {
                    shortest = static_cast<int>(i);
                    continue;
                }
                const Process &best = processes[static_cast<std::size_t>(shortest)];
                if (processes[i].burstTime < best.burstTime
                    || (processes[i].burstTime == best.burstTime
                        && processes[i].arrivalTime < best.arrivalTime)) {
                    shortest = static_cast<int>(i);
                }
            }

            // Idle ticks are not recorded as Gantt segments (matches the app).
            if (shortest == -1) {
                ++currentTime;
                continue;
            }

            Process &p = processes[static_cast<std::size_t>(shortest)];
            const int startTime = currentTime;
            currentTime += p.burstTime;

            p.completionTime = currentTime;
            p.turnaroundTime = p.completionTime - p.arrivalTime;
            p.waitingTime = p.turnaroundTime - p.burstTime;
            p.remainingTime = 0;

            result.ganttChart.push_back({p.pid, startTime, currentTime});
            finished[static_cast<std::size_t>(shortest)] = true;
            ++completed;
        }

        result.processes = processes;
        std::sort(result.processes.begin(), result.processes.end(),
                  [](const Process &a, const Process &b) { return a.pid < b.pid; });
        result.computeAverages();
        return result;
    }

    static const char *name() { return "SJF"; }
};

} // namespace sjf

#endif // REFERENCE_SJF_H
