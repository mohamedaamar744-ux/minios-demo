/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#ifndef AGINGPRIORITYSCHEDULER_H
#define AGINGPRIORITYSCHEDULER_H

#include <string>
#include "PriorityScheduler.h"
using namespace std;


class Process;
class ReadyQueue;

/*AgingPriorityScheduler (Special class)Priority scheduling plus aging*/
class AgingPriorityScheduler : public PriorityScheduler {
private:
    int agingInterval;   // ticks a process must wait before it is aged
    int agingStep;       // how much the priority number is lowered

public:
    // Default constructor
    AgingPriorityScheduler();

    // Parameterized constructor
    AgingPriorityScheduler(int schedulerId, const string& name,
                           const string& description, bool preemptive,
                           int agingInterval, int agingStep);


    // Converting constructor: builds an AgingPriorityScheduler from an existing PriorityScheduler p and adds its extra data(agingInterval and agingStep)
    AgingPriorityScheduler(const PriorityScheduler& p,
                           int agingInterval, int agingStep);


    // Prints the PriorityScheduler info plus agingInterval and agingStep
    void displayInfo() const override;

    //Increases the priority of processes that have waited long enough, then selects the next process using PriorityScheduler.
    Process* selectNext(const ReadyQueue& queue, int currentTick) override;


    int getAgingInterval() const;
    int getAgingStep() const;
    void setAgingInterval(int agingInterval);
    void setAgingStep(int agingStep);
};


#endif // AGINGPRIORITYSCHEDULER_H
