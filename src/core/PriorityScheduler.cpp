/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#include "PriorityScheduler.h"
#include "Process.h"
#include "ReadyQueue.h"
#include <iostream>

using namespace std;

PriorityScheduler::PriorityScheduler() : Scheduler() {
    preemptive = false;
    dispatchCount = 0;
}

PriorityScheduler::PriorityScheduler(int schedulerId, const string& name,
                                     const string& description, bool preemptive)
    : Scheduler(schedulerId, name, description) {
    this->preemptive = preemptive;
    dispatchCount = 0;
}

void PriorityScheduler::displayInfo() const {
    cout << "Scheduler ID: " << schedulerId << endl;
    cout << "Name: " << name << endl;
    cout << "Description: " << description << endl;
    cout << "Type: " << (preemptive ? "Preemptive" : "Non-Preemptive") << endl;
    cout << "Dispatch Count: " << dispatchCount << endl;
}

Process* PriorityScheduler::selectNext(const ReadyQueue& queue, int currentTick) {
    // unused parameter in PriorityScheduler
    (void)currentTick;

    if (queue.isEmpty()) {
        return nullptr;
    }

    Process* best = nullptr;

    for (int i = 0; i < queue.getCount(); i++) {
        Process* current = queue.at(i);
        if (current == nullptr) {
            continue;
        }

        if (best == nullptr) {
            best = current;
            continue;
        }

        // Smaller priority number means higher priority (1 is highest)
        if (current->getPriority() < best->getPriority()) {
            best = current;
        } else if (current->getPriority() == best->getPriority()) {
            // Tie-break : earlier arrival time then smaller ID
            if (current->getArrivalTime() < best->getArrivalTime()) {
                best = current;
            } else if (current->getArrivalTime() == best->getArrivalTime() &&
                       current->getProcessId() < best->getProcessId()) {
                best = current;
            }
        }
    }

    // count only when a valid process is selected
    if (best != nullptr) {
        dispatchCount++;
    }

    return best;
}
// checks if Scheduler is preemptive

bool PriorityScheduler::isPreemptive() const {
    return preemptive;
}
// setter and getter for PriorityScheduler

int PriorityScheduler::getDispatchCount() const {
    return dispatchCount;
}

void PriorityScheduler::setPreemptive(bool preemptive) {
    this->preemptive = preemptive;
}
