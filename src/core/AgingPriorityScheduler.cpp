/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#include "AgingPriorityScheduler.h"
#include "Process.h"
#include "ReadyQueue.h"
#include <iostream>

using namespace std;

AgingPriorityScheduler::AgingPriorityScheduler() : PriorityScheduler() {
    agingInterval = 5;
    agingStep = 1;
}

AgingPriorityScheduler::AgingPriorityScheduler(int schedulerId, const string& name,
                                               const string& description, bool preemptive,
                                               int agingInterval, int agingStep)
    : PriorityScheduler(schedulerId, name, description, preemptive) {
    this->agingInterval = agingInterval;
    this->agingStep = agingStep;
}
// Converting constructor for converting PriorityScheduler to AgingPriorityScheduler
AgingPriorityScheduler::AgingPriorityScheduler(const PriorityScheduler& p,
                                               int agingInterval, int agingStep)
    : PriorityScheduler(p.getSchedulerId(), p.getName(), p.getDescription(), p.isPreemptive()) {
    this->agingInterval = agingInterval;
    this->agingStep = agingStep;
}

void AgingPriorityScheduler::displayInfo() const {
    cout << "Scheduler ID: " << schedulerId << endl;
    cout << "Name: " << name << endl;
    cout << "Description: " << description << endl;
    cout << "Preemptive: " << (isPreemptive() ? "Yes" : "No") << endl;
    cout << "Aging Interval: " << agingInterval << endl;
    cout << "Aging Step: " << agingStep << endl;
    cout << "Dispatch Count: " << getDispatchCount() << endl;
}

Process* AgingPriorityScheduler::selectNext(const ReadyQueue& queue, int currentTick) {
    for (int i = 0; i < queue.getCount(); i++) {
        Process* proc = queue.at(i);
        if (proc != nullptr) {
            int waited = currentTick - proc->getLastPriorityChangeTick();
            // Boost priority for processes waitng long enough before selecting
            if (waited >= agingInterval) {
                proc->boostPriority(agingStep, currentTick);
            }
        }
    }
    // Select next process using PriorityScheduler after aging
    return PriorityScheduler::selectNext(queue, currentTick);
}
// setters and getters for agingInterval and agingStep

int AgingPriorityScheduler::getAgingInterval() const {
    return agingInterval;
}

int AgingPriorityScheduler::getAgingStep() const {
    return agingStep;
}

void AgingPriorityScheduler::setAgingInterval(int agingInterval) {
    this->agingInterval = agingInterval;
}

void AgingPriorityScheduler::setAgingStep(int agingStep) {
    this->agingStep = agingStep;
}
