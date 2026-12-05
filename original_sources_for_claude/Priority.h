// Priority.h — Priority scheduling (preemptive). Lower value = higher priority.
// Self-contained, header-only reference. Same logic as algorithms/PriorityScheduler.cpp.
#ifndef REFERENCE_PRIORITY_H
#define REFERENCE_PRIORITY_H

#include <algorithm>
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace priority {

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

class PriorityScheduler
{
public:
    static Result schedule(std::vector<Process> processes)
    {
        Result result;
        if (processes.empty())
            return result;

        for (Process &p : processes) {
            if (p.arrivalTime < 0)
                throw std::invalid_argument("Arrival Time cannot be negative.");
            if (p.burstTime <= 0)
                throw std::invalid_argument("Burst Time must be greater than zero.");
            p.remainingTime = p.burstTime;
            p.completionTime = p.turnaroundTime = p.waitingTime = 0;
        }

        const std::size_t n = processes.size();
        std::size_t completed = 0;
        int currentTime = 0;

        // Simulated one time unit per iteration so a higher-priority arrival preempts.
        while (completed < n) {
            int selected = -1;
            int bestPriority = INT_MAX;
            int bestArrival = INT_MAX;
            for (std::size_t i = 0; i < n; ++i) {
                const Process &p = processes[i];
                if (p.arrivalTime > currentTime || p.remainingTime == 0)
                    continue;
                // Ties: earlier arrival, then lower index (first in input).
                if (p.priority < bestPriority
                    || (p.priority == bestPriority && p.arrivalTime < bestArrival)) {
                    bestPriority = p.priority;
                    bestArrival = p.arrivalTime;
                    selected = static_cast<int>(i);
                }
            }

            if (selected == -1) {
                appendTick(result.ganttChart, -1, currentTime);
                ++currentTime;
                continue;
            }

            Process &p = processes[static_cast<std::size_t>(selected)];
            --p.remainingTime;
            appendTick(result.ganttChart, p.pid, currentTime);
            ++currentTime;

            if (p.remainingTime == 0) {
                ++completed;
                p.completionTime = currentTime;
                p.turnaroundTime = p.completionTime - p.arrivalTime;
                p.waitingTime = p.turnaroundTime - p.burstTime;
            }
        }

        result.processes = processes;
        std::sort(result.processes.begin(), result.processes.end(),
                  [](const Process &a, const Process &b) { return a.pid < b.pid; });
        result.computeAverages();
        return result;
    }

    static const char *name() { return "Priority (Preemptive)"; }

private:
    // Extends the last segment if the same pid (or idle) ran in the previous tick.
    static void appendTick(std::vector<GanttSegment> &gantt, int pid, int time)
    {
        if (!gantt.empty() && gantt.back().pid == pid && gantt.back().endTime == time)
            ++gantt.back().endTime;
        else
            gantt.push_back({pid, time, time + 1});
    }
};

} // namespace priority

#endif // REFERENCE_PRIORITY_H
