/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#include "Process.h"
#include <iostream>
using namespace std;
Process::Process()
{
    processId = 0;
    name = "";
    arrivalTime = 0;
    burstTime = 0;
    remainingTime = 0;
    priority = 1;
    originalPriority = 1;
    memoryKB = 0;
    processClass = ProcessClass::INTERACTIVE;
    state = ProcessState::NEW;
    finishTime = -1;
    lastPriorityChangeTick = 0;
}

Process::Process(int processId, const string &name, int arrivalTime, int burstTime,
                 int priority, int memoryKB,
                 ProcessClass processClass)
{
    this->processId = processId;
    this->name = name;
    this->arrivalTime = arrivalTime;
    this->burstTime = burstTime;
    this->remainingTime = burstTime;
    this->priority = priority;
    this->originalPriority = priority;
    this->memoryKB = memoryKB;
    this->processClass = processClass;
    this->state = ProcessState::NEW;
    this->finishTime = -1;
    this->lastPriorityChangeTick = arrivalTime;
}
int Process::getProcessId() const
{
    return processId;
}

string Process::getName() const
{
    return name;
}

int Process::getArrivalTime() const
{
    return arrivalTime;
}

int Process::getBurstTime() const
{
    return burstTime;
}

int Process::getRemainingTime() const
{
    return remainingTime;
}

int Process::getPriority() const
{
    return priority;
}

int Process::getOriginalPriority() const
{
    return originalPriority;
}

int Process::getMemoryKB() const
{
    return memoryKB;
}

ProcessClass Process::getProcessClass() const
{
    return processClass;
}

ProcessState Process::getState() const
{
    return state;
}

int Process::getFinishTime() const
{
    return finishTime;
}

int Process::getLastPriorityChangeTick() const
{
    return lastPriorityChangeTick;
}

void Process::setProcessId(int processId)
{
    this->processId = processId;
}

void Process::setName(const string& name)
{
    this->name = name;
}

void Process::setArrivalTime(int arrivalTime)
{
    this->arrivalTime = arrivalTime;
}

void Process::setBurstTime(int burstTime)
{
    this->burstTime = burstTime;
}

void Process::setRemainingTime(int remainingTime)
{
    this->remainingTime = remainingTime;
}

void Process::setPriority(int priority)
{
    this->priority = priority;
}

void Process::setOriginalPriority(int originalPriority)
{
    this->originalPriority = originalPriority;
}

void Process::setMemoryKB(int memoryKB)
{
    this->memoryKB = memoryKB;
}

void Process::setProcessClass(ProcessClass processClass)
{
    this->processClass = processClass;
}

void Process::setFinishTime(int finishTime)
{
    this->finishTime = finishTime;
}

void Process::setLastPriorityChangeTick(int tick)
{
    this->lastPriorityChangeTick = tick;
}

// Changes the process state only if the transition is valid.
bool Process::setState(ProcessState newState)
{
    if (state == ProcessState::NEW &&
        newState == ProcessState::READY)
    {
        state = newState;
        return true;
    }

    if (state == ProcessState::READY &&
        newState == ProcessState::RUNNING)
    {
        state = newState;
        return true;
    }

    if (state == ProcessState::RUNNING &&
        (newState == ProcessState::READY ||
         newState == ProcessState::TERMINATED))
    {
        state = newState;
        return true;
    }

    return false;
}

// Decreases the remaining time by one tick.
void Process::runOneTick()
{
    if (remainingTime > 0)
        remainingTime--;
}

// Decreases the priority number without going below 1.
void Process::boostPriority(int step, int tick)
{
    if (step <= 0)
        return;

    priority -= step;

    if (priority < 1)
        priority = 1;// as priotry 1 does not need any improve 

    lastPriorityChangeTick = tick;
}

// Calculate Turnaround Time
int Process::calculateTurnaround() const
{
    if (state != ProcessState::TERMINATED)
        return -1;// As process does not finish yet  so return -1 as itsnot available 

    return finishTime - arrivalTime;
}

// Calculate Waiting Time
int Process::calculateWaiting() const
{
    int turnaround = calculateTurnaround();

    if (turnaround == -1)
        return -1;

    return turnaround - burstTime;
}

// Reset Process
// Restores the process to its initial values.
void Process::reset()
{
    remainingTime = burstTime;
    priority = originalPriority;
    state = ProcessState::NEW;
    finishTime = -1;
    lastPriorityChangeTick = arrivalTime;
}

// Prints all process information.
void Process::displayProcess() const
{
    cout << " Process Information \n";

    cout << "Process ID: " << processId << endl;
    cout << "Name: " << name << endl;
    cout << "Arrival Time: " << arrivalTime << endl;
    cout << "Burst Time: " << burstTime << endl;
    cout << "Remaining Time: " << remainingTime << endl;
    cout << "Priority: " << priority << endl;
    cout << "Original Priority: " << originalPriority << endl;
    cout << "Memory: " << memoryKB << " KB" << endl;

    cout << "Process Class: "
         << processClassToString(processClass) << endl;

    cout << "State: " << processStateToString(state) << endl;// change enum to string 
    cout << "Finish Time: " << finishTime << endl;

    cout << "Last Priority Change Tick: "
         << lastPriorityChangeTick << endl;

    cout << "Turnaround Time: "
         << calculateTurnaround() << endl;

    cout << "Waiting Time: "
         << calculateWaiting() << endl;

    
}


