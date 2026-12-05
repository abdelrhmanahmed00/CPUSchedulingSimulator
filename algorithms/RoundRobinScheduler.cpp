#include "RoundRobinScheduler.h"

#include <algorithm>
#include <queue>

RoundRobinScheduler::RoundRobinScheduler(int timeQuantum)
    : m_timeQuantum(timeQuantum)
{
    if (m_timeQuantum <= 0)
        m_timeQuantum = 1;
}

ScheduleResult RoundRobinScheduler::schedule(const std::vector<Process> &input) const
{
    std::vector<Process> processes = input;

    ScheduleResult result;
    if (processes.empty())
        return result;

    // Sort by arrival time for deterministic enqueue order; stable_sort
    // preserves the original order among ties, matching FCFS conventions.
    std::stable_sort(processes.begin(), processes.end(),
                      [](const Process &a, const Process &b) {
                          return a.arrivalTime < b.arrivalTime;
                      });

    for (Process &p : processes)
        p.remainingTime = p.burstTime;

    std::queue<int> readyQueue;        // indices into `processes`
    int currentTime = 0;
    int completed = 0;
    const int n = static_cast<int>(processes.size());
    int nextArrival = 0;               // index of the next process to enqueue

    // Enqueue all processes that have arrived at time 0.
    while (nextArrival < n && processes[static_cast<size_t>(nextArrival)].arrivalTime <= currentTime) {
        readyQueue.push(nextArrival);
        ++nextArrival;
    }

    while (completed < n) {
        if (readyQueue.empty()) {
            // CPU is idle — advance to the next arriving process.
            if (nextArrival < n) {
                const int idleEnd = processes[static_cast<size_t>(nextArrival)].arrivalTime;
                result.ganttChart.push_back({-1, currentTime, idleEnd});
                currentTime = idleEnd;
                while (nextArrival < n && processes[static_cast<size_t>(nextArrival)].arrivalTime <= currentTime) {
                    readyQueue.push(nextArrival);
                    ++nextArrival;
                }
            }
            continue;
        }

        const int idx = readyQueue.front();
        readyQueue.pop();
        Process &p = processes[static_cast<size_t>(idx)];

        const int runTime = std::min(m_timeQuantum, p.remainingTime);
        const int startTime = currentTime;
        currentTime += runTime;
        p.remainingTime -= runTime;

        // Merge adjacent segments belonging to the same process (can happen
        // when a process is the only one in the queue and re-enqueues itself).
        if (!result.ganttChart.empty() &&
            result.ganttChart.back().pid == p.pid &&
            result.ganttChart.back().endTime == startTime) {
            result.ganttChart.back().endTime = currentTime;
        } else {
            result.ganttChart.push_back({p.pid, startTime, currentTime});
        }

        // Enqueue any processes that arrived during this quantum before
        // re-enqueuing the current process, so newly arrived processes wait
        // behind whatever was already in the queue — but ahead of the
        // preempted process, matching the standard RR convention.
        while (nextArrival < n && processes[static_cast<size_t>(nextArrival)].arrivalTime <= currentTime) {
            readyQueue.push(nextArrival);
            ++nextArrival;
        }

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

std::string RoundRobinScheduler::name() const
{
    return "Round Robin";
}
