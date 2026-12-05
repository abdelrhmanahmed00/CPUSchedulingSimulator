#ifndef ROUNDROBINSCHEDULER_H
#define ROUNDROBINSCHEDULER_H

#include "SchedulingAlgorithm.h"

// Preemptive Round Robin: each process runs for at most one time quantum
// before being moved to the back of the ready queue.
class RoundRobinScheduler : public SchedulingAlgorithm
{
public:
    explicit RoundRobinScheduler(int timeQuantum = 2);

    ScheduleResult schedule(const std::vector<Process> &input) const override;
    std::string name() const override;

private:
    int m_timeQuantum;
};

#endif // ROUNDROBINSCHEDULER_H
