/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#ifndef OPERATING_SYSTEM_H
#define OPERATING_SYSTEM_H

#include <iostream>
#include <string>
#include <vector>
#include "Enums.h"
#include "ReadyQueue.h"

class Process;
class Scheduler;
class GanttEntry;

// Results of one simulation, calculated from the processes and the timeline
struct SimulationMetrics
{
    double avgWaiting = 0;
    double avgTurnaround = 0;
    double cpuUtilization = 0;   // percent
    int preemptions = 0;
    int contextSwitches = 0;     // CPU moved to a different process
    int completed = 0;
    int totalTicks = 0;
};

// A record of something that happened inside runSimulation (read by the GUI only)
enum class EventType { ADMITTED, AGED, SELECTED, PREEMPTED, FINISHED };

struct Candidate { int id; int priority; int arrival; };

struct SimEvent
{
    int tick;                           // the tick being executed
    EventType type;
    int processId;
    int oldPriority = 0;                // AGED only
    int newPriority = 0;                // AGED only
    std::vector<Candidate> candidates;  // SELECTED only: the queue the scheduler chose from
    std::vector<int> queue;             // ready queue (insertion order) after the event
};

class OperatingSystem
{
private:
    // Maximum capacity of each array
    static const int MAX_SCHEDULERS = 10;
    static const int MAX_PROCESSES = 100;
    static const int MAX_TIMELINE_ENTRIES = 1000;

    // Arrays owned by the OperatingSystem
    Scheduler** schedulers;
    Process** processes;
    GanttEntry** timeline;

    // Stores processes waiting for CPU execution
    ReadyQueue readyQueue;

    // Scheduler currently used to execute processes
    Scheduler* activeScheduler;

    // Current simulation time and available system memory
    int currentTick;
    int totalMemoryKB;

    int schedulerCount;
    int processCount;
    int timelineCount;

    std::vector<SimEvent> events;       // cleared by resetSimulation()

    void record(EventType type, int processId, int oldPriority = 0, int newPriority = 0,
                const std::vector<Candidate>& candidates = {});
    bool validateProcess(const std::string& name, int arrival, int burst, int priority,
                         int memoryKB, int memoryOfOthers, std::string& error) const;
    int indexOfProcess(int processId) const;

    // IDs assigned to newly created objects
    int nextSchedulerId;
    int nextProcessId;
    int nextEntryId;

public:
    OperatingSystem();
    ~OperatingSystem();

    Scheduler* findScheduler(int schedulerId);
    Process* findProcess(int processId);

    int getUsedMemory() const;

    void createScheduler();
    void addProcess();
    void selectScheduler();

    void resetSimulation();

    void viewProcesses() const;
    void viewReadyQueue() const;
    void viewTimeline() const;

    void displayAllSchedulers() const;

    void runSimulation(int ticks);
    void compareSchedulers();

    // ---- Overloads that take values directly (used by the console and the GUI) ----
    // On failure they return false, change nothing and fill 'error'.
    bool addProcess(const std::string& name, int arrival, int burst, int priority,
                    int memoryKB, ProcessClass processClass, std::string& error);
    bool createScheduler(SchedulerType type, const std::string& name, bool preemptive,
                         int agingInterval, int agingStep, std::string& error);
    bool selectSchedulerById(int schedulerId);
    // Runs both schedulers from a clean state, then resets and restores the active one
    bool compareSchedulers(int firstId, int secondId,
                           SimulationMetrics& first, SimulationMetrics& second);
    SimulationMetrics computeMetrics() const;

    // Allowed only while the clock is 0, so no queue or timeline entry points at the process
    bool removeProcess(int processId, std::string& error);
    bool editProcess(int processId, const std::string& name, int arrival, int burst,
                     int priority, int memoryKB, ProcessClass processClass, std::string& error);
    const std::vector<SimEvent>& getEvents() const;

    // ---- Read-only access ----
    int getCurrentTick() const;
    int getTotalMemory() const;
    int getReservedMemory() const;   // memory needed by all processes after a reset
    int getProcessCount() const;
    const Process* getProcessAt(int index) const;
    int getSchedulerCount() const;
    const Scheduler* getSchedulerAt(int index) const;
    const Scheduler* getActiveScheduler() const;
    const ReadyQueue& getReadyQueue() const;
    int getTimelineCount() const;
    const GanttEntry* getTimelineEntry(int index) const;
};

#endif 