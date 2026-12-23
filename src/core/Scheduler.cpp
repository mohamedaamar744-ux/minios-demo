/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#include "Scheduler.h"
#include "Process.h"
#include "ReadyQueue.h"

// static member defintion
int Scheduler::totalSchedulers = 0;

Scheduler::Scheduler() {
    schedulerId = 0;
    name = "";
    description = "";
    totalSchedulers++;
}

Scheduler::Scheduler(int id, string n, string d) {
    schedulerId = id;
    name = n;
    description = d;
    totalSchedulers++;
}

Scheduler::~Scheduler() {

}
// checks if scheduler supports preemption (false by default)

bool Scheduler::isPreemptive() const {
    return false;
}
// getters for scheduler attributes

int Scheduler::getSchedulerId() const {
    return schedulerId;
}

string Scheduler::getName() const {
    return name;
}

string Scheduler::getDescription() const {
    return description;
}

int Scheduler::getTotalSchedulers() {
    return totalSchedulers;
}
