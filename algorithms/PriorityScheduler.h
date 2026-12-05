#ifndef PRIORITYSCHEDULER_H
#define PRIORITYSCHEDULER_H

#include "SchedulingAlgorithm.h"

// Preemptive Priority Scheduling: at every time unit, among all arrived
// processes, the one with the lowest priority number (highest priority)
// runs. A newly arrived process with higher priority preempts the currently
// running process. Ties in priority are broken by earlier arrival time.
class PriorityScheduler : public SchedulingAlgorithm
{
public:
    ScheduleResult schedule(const std::vector<Process> &input) const override;
    std::string name() const override;
};

#endif // PRIORITYSCHEDULER_H
