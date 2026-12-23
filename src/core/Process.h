/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/
#ifndef PROCESS_H
#define PROCESS_H
#include <iostream>
#include <string>
#include "Enums.h"

using namespace std;


// represents a single process in the MinOS CPU scheduler
class Process { 
   // attributes of class
private:
    int processId; 
    string name;
    int arrivalTime; 
    int burstTime; 
    int remainingTime; 
    int priority; 
    int originalPriority;
    int memoryKB; 
    ProcessClass processClass; 
    ProcessState state; 
    int finishTime;
    int lastPriorityChangeTick;
 
public:
    // default constructor
    Process(); 
    // parameterized constructor with default argument
    Process(int processId, const string& name, int arrivalTime, int burstTime,
            int priority, int memoryKB, ProcessClass processClass = ProcessClass::INTERACTIVE);

    // Getters
    int getProcessId() const;
    string getName() const;
    int getArrivalTime() const;
    int getBurstTime() const;
    int getRemainingTime() const;
    int getPriority() const;
    int getOriginalPriority() const;
    int getMemoryKB() const;
    ProcessClass getProcessClass() const;
    ProcessState getState() const;
    int getFinishTime() const;
    int getLastPriorityChangeTick() const;
    
    // Setters
    void setProcessId(int processId);
    void setName(const string& name);
    void setArrivalTime(int arrivalTime);
    void setBurstTime(int burstTime);
    void setRemainingTime(int remainingTime);
    void setPriority(int priority);
    void setOriginalPriority(int originalPriority);
    void setMemoryKB(int memoryKB);
    void setProcessClass(ProcessClass processClass);
    void setFinishTime(int finishTime);
    void setLastPriorityChangeTick(int tick);

    //methods for execution and state

    // Change state only if transition is valid
    bool setState(ProcessState newState);
    // Decrease remainingTime by 1 tick
    void runOneTick();
    // Lower priority number by step (min 1) and record tick
    void boostPriority(int step, int tick);
    // Return finishTime - arrivalTime (-1 if not terminated)
    int calculateTurnaround() const;
    // Return turnaround - burstTime (-1 if not terminated)
    int calculateWaiting() const;
    // Reset process to initial values
    void reset();
    // Print process details
    void displayProcess() const;
};

#endif
