#include "PriorityScheduler.h"

#include <algorithm>
#include <climits>
#include <stdexcept>

// Preemptive Priority Scheduling — at each time unit, the scheduler selects
// the arrived process with the lowest priority number (highest priority).
// If a process with higher priority arrives while another process is executing,
// it preempts the currently running process.
// Ties in priority are broken by earlier arrival time, and then by PID.
ScheduleResult PriorityScheduler::schedule(const std::vector<Process> &input) const
{
    std::vector<Process> processes = input;

    ScheduleResult result;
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

    int completed = 0;
    int currentTime = 0;
    const int n = static_cast<int>(processes.size());

    while (completed < n) {
        int selected = -1;
        int bestPriority = INT_MAX;
        int bestArrival = INT_MAX;

        // Choose the arrived process with the highest priority (lowest priority value).
        for (int i = 0; i < n; ++i) {
            const Process &p = processes[static_cast<size_t>(i)];
            if (p.arrivalTime <= currentTime && p.remainingTime > 0) {
                if (p.priority < bestPriority) {
                    bestPriority = p.priority;
                    bestArrival = p.arrivalTime;
                    selected = i;
                } else if (p.priority == bestPriority) {
                    if (p.arrivalTime < bestArrival) {
                        bestArrival = p.arrivalTime;
                        selected = i;
                    }
                }
            }
        }

        // CPU is idle until another process arrives.
        if (selected == -1) {
            if (!result.ganttChart.empty() &&
                result.ganttChart.back().pid == -1 &&
                result.ganttChart.back().endTime == currentTime) {
                ++result.ganttChart.back().endTime;
            } else {
                result.ganttChart.push_back({-1, currentTime, currentTime + 1});
            }
            ++currentTime;
            continue;
        }

        Process &p = processes[static_cast<size_t>(selected)];
        --p.remainingTime;

        // Merge adjacent time units belonging to the same process.
        if (!result.ganttChart.empty() &&
            result.ganttChart.back().pid == p.pid &&
            result.ganttChart.back().endTime == currentTime) {
            ++result.ganttChart.back().endTime;
        } else {
            result.ganttChart.push_back({p.pid, currentTime, currentTime + 1});
        }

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

std::string PriorityScheduler::name() const
{
    return "Priority (Preemptive)";
}
