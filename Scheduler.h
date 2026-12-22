
/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <iostream>
#include <string>
using namespace std;
class Process;
class ReadyQueue;
class Scheduler// Abstract base class that  provides a standard interface for selecting.
{
protected:
    int schedulerId;
    string name;
    string description;
    static int totalSchedulers;
public:
    Scheduler();
    Scheduler(int id, string n, string d);
    virtual ~Scheduler();
    virtual void displayInfo() const = 0;
     // Pure virtual function that selects the next process and from the ready queue based on the current tick
    virtual Process* selectNext(
        const ReadyQueue& queue,
        int currentTick
    ) = 0;
    virtual bool isPreemptive() const; // Virtual function that checks whether the scheduler supports preemption returns false by default.
    int getSchedulerId() const;
    string getName() const;
    string getDescription() const;
    static int getTotalSchedulers();
};

#endif
