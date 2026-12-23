/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#ifndef PRIORITYSCHEDULER_H
#define PRIORITYSCHEDULER_H

#include <string>
#include "Scheduler.h"
using namespace std;


class Process;
class ReadyQueue;

/*PriorityScheduler (Mid class) Picks the process with the best priority*/
class PriorityScheduler : public Scheduler {
private:
    bool preemptive;      // true if a running process can be replaced
    int dispatchCount;    // number of times selectNext() returned a process

public:

    PriorityScheduler();

    // Parameterized constructor
    PriorityScheduler(int schedulerId, const string& name,
                      const string& description, bool preemptive);


    // Prints the scheduler id, name, description, type (preemptive or not) and dispatchCount
    void displayInfo() const override;


   // Selects the process with the highest priority (lowest number), breaking ties by arrival time then process ID
   //returns nullptr if empty and increments dispatchCount when a process is selected.
    Process* selectNext(const ReadyQueue& queue, int currentTick) override;

    bool isPreemptive() const override;


    int getDispatchCount() const;
    void setPreemptive(bool preemptive);
};

#endif // PRIORITYSCHEDULER_H
