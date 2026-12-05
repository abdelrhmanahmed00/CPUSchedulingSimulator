// RoundRobin.h — Round Robin (preemptive, fixed time quantum).
// Self-contained, header-only reference. Same logic as algorithms/RoundRobinScheduler.cpp.
#ifndef REFERENCE_ROUNDROBIN_H
#define REFERENCE_ROUNDROBIN_H

#include <algorithm>
#include <cstddef>
#include <queue>
#include <vector>

namespace rr {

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

class RoundRobinScheduler
{
public:
    explicit RoundRobinScheduler(int timeQuantum = 2)
        : m_timeQuantum(timeQuantum > 0 ? timeQuantum : 1)
    {
    }

    Result schedule(std::vector<Process> processes) const
    {
        Result result;
        if (processes.empty())
            return result;

        std::stable_sort(processes.begin(), processes.end(),
                         [](const Process &a, const Process &b) {
                             return a.arrivalTime < b.arrivalTime;
                         });
        for (Process &p : processes)
            p.remainingTime = p.burstTime;

        const std::size_t n = processes.size();
        std::queue<std::size_t> readyQueue; // indices into `processes`
        std::size_t nextArrival = 0;
        std::size_t completed = 0;
        int currentTime = 0;

        auto enqueueArrived = [&] {
            while (nextArrival < n && processes[nextArrival].arrivalTime <= currentTime)
                readyQueue.push(nextArrival++);
        };

        enqueueArrived();

        while (completed < n) {
            if (readyQueue.empty()) {
                // Jump the clock to the next arrival and record the idle gap.
                const int idleEnd = processes[nextArrival].arrivalTime;
                result.ganttChart.push_back({-1, currentTime, idleEnd});
                currentTime = idleEnd;
                enqueueArrived();
                continue;
            }

            const std::size_t idx = readyQueue.front();
            readyQueue.pop();
            Process &p = processes[idx];

            const int runTime = std::min(m_timeQuantum, p.remainingTime);
            const int startTime = currentTime;
            currentTime += runTime;
            p.remainingTime -= runTime;

            if (!result.ganttChart.empty() && result.ganttChart.back().pid == p.pid
                && result.ganttChart.back().endTime == startTime)
                result.ganttChart.back().endTime = currentTime;
            else
                result.ganttChart.push_back({p.pid, startTime, currentTime});

            // New arrivals are queued ahead of the preempted process (standard RR).
            enqueueArrived();

            if (p.remainingTime > 0) {
                readyQueue.push(idx);
            } else {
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

    int timeQuantum() const { return m_timeQuantum; }
    static const char *name() { return "Round Robin"; }

private:
    int m_timeQuantum;
};

} // namespace rr

#endif // REFERENCE_ROUNDROBIN_H
