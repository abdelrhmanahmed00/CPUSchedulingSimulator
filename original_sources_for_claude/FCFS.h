// FCFS.h — First Come, First Served (non-preemptive).
// Self-contained, header-only reference. Same logic as algorithms/FCFSScheduler.cpp.
#ifndef REFERENCE_FCFS_H
#define REFERENCE_FCFS_H

#include <algorithm>
#include <vector>

namespace fcfs {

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

class FCFSScheduler
{
public:
    static Result schedule(std::vector<Process> processes)
    {
        // stable_sort keeps input order on arrival ties.
        std::stable_sort(processes.begin(), processes.end(),
                         [](const Process &a, const Process &b) {
                             return a.arrivalTime < b.arrivalTime;
                         });

        Result result;
        int currentTime = 0;

        for (Process &p : processes) {
            if (currentTime < p.arrivalTime) {
                result.ganttChart.push_back({-1, currentTime, p.arrivalTime});
                currentTime = p.arrivalTime;
            }

            const int startTime = currentTime;
            p.waitingTime = currentTime - p.arrivalTime;
            p.completionTime = currentTime + p.burstTime;
            p.turnaroundTime = p.completionTime - p.arrivalTime;
            p.remainingTime = 0;
            currentTime = p.completionTime;

            result.ganttChart.push_back({p.pid, startTime, p.completionTime});
            result.processes.push_back(p);
        }

        std::sort(result.processes.begin(), result.processes.end(),
                  [](const Process &a, const Process &b) { return a.pid < b.pid; });
        result.computeAverages();
        return result;
    }

    static const char *name() { return "FCFS"; }
};

} // namespace fcfs

#endif // REFERENCE_FCFS_H
