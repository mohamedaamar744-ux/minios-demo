/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#include "OperatingSystem.h"
#include "Enums.h"
#include "Scheduler.h"
#include "PriorityScheduler.h"
#include "AgingPriorityScheduler.h"
#include "Process.h"
#include "GanttEntry.h"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;


// Constructor: creates the three arrays, the ready queue and the 2 sample schedulers.
// readyQueue is a normal data member, so it is built in the initializer list.
OperatingSystem::OperatingSystem() : readyQueue("Ready Queue") {
    // Create the three arrays of pointers (the controller owns them)
    schedulers = new Scheduler*[MAX_SCHEDULERS];
    processes = new Process*[MAX_PROCESSES];
    timeline = new GanttEntry*[MAX_TIMELINE_ENTRIES];

    // Every slot starts empty (nullptr) so we never use garbage pointers
    for (int i = 0; i < MAX_SCHEDULERS; i++)
        schedulers[i] = nullptr;
    for (int i = 0; i < MAX_PROCESSES; i++)
       processes[i] = nullptr;
    for (int i = 0; i < MAX_TIMELINE_ENTRIES; i++)
       timeline[i] = nullptr;

    // No objects yet, so every counter is 0
    schedulerCount = 0;
    processCount = 0;
    timelineCount = 0;

    // IDs start at 1 (rule C1)
    nextSchedulerId = 1;
    nextProcessId = 1;
    nextEntryId = 1;

    currentTick = 0;        // the simulation starts at time 0
    totalMemoryKB = 1024;   // total memory of the system

    // Sample scheduler 1: non-preemptive Priority scheduler
    schedulers[schedulerCount++] = new PriorityScheduler(
        nextSchedulerId++, "Priority", "Non-preemptive priority scheduling", false);
    // Sample scheduler 2: Aging Priority scheduler (interval 5, step 1)
    schedulers[schedulerCount++] = new AgingPriorityScheduler(
        nextSchedulerId++, "Aging Priority", "Priority scheduling with aging", false, 5, 1);

    // The first scheduler is the active one (rule R3). It only points to an object inside the array.
    activeScheduler = schedulers[0];
}

// Destructor: the controller owns every object, so it deletes them all.
OperatingSystem::~OperatingSystem() {
    for (int i = 0; i < timelineCount; i++) delete timeline[i];     // delete every GanttEntry
    for (int i = 0; i < processCount; i++) delete processes[i];     // delete every Process
    for (int i = 0; i < schedulerCount; i++) delete schedulers[i];  // delete every Scheduler (virtual destructor)
    delete[] timeline;      // delete the arrays themselves
    delete[] processes;
    delete[] schedulers;

}

// Searches the schedulers array for the given ID.
// Returns the pointer if found, nullptr if no scheduler has this ID
Scheduler* OperatingSystem::findScheduler(int schedulerId) {
    for (int i = 0; i < schedulerCount; i++) {
        if (schedulers[i]->getSchedulerId() == schedulerId) return schedulers[i];
    } return nullptr;}
// Searches the processes array for the given ID.
// Returns the pointer if found, nullptr if no process has this ID
Process* OperatingSystem::findProcess(int processId) {
    for (int i = 0; i < processCount; i++) {
        if (processes[i]->getProcessId() == processId) return processes[i];
    }
    return nullptr;
}

// Returns the memory used by all processes that are NOT terminated.
int OperatingSystem::getUsedMemory() const {
    int used = 0;
    for (int i = 0; i < processCount; i++) {
        if (processes[i]->getState() != ProcessState::TERMINATED) {
            used += processes[i]->getMemoryKB();   // add the memory of this living process
        }
    }
    return used;
}

// Menu option 1: asks for the type, name and settings, then creates the scheduler.
// Every input is checked before anything is created, so a wrong input never changes the system.
void OperatingSystem::createScheduler() {
    // C3: do not create anything when the array is full
    if (schedulerCount >= MAX_SCHEDULERS) {
        cout << "System full: cannot create more schedulers.\n";
        return;
    }

    // Read and check the type (only 1 or 2 are allowed)
  int type;
cout << "Scheduler type (1 = Priority, 2 = Aging Priority): ";
 if (!(cin >> type) || (type != 1 && type != 2)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Error: invalid scheduler type.\n";
    return;
}
  cin.ignore(10000, '\n');
    // Read the name with getline because it may contain spaces
    string name;
    cout << "Name: ";
    getline(cin, name);
    if (name.empty()) {
        cout << "Error: name cannot be empty.\n";
        return;
    }

    // Read whether the scheduler can interrupt a running process
    int preemptive;
    cout << "Preemptive? (1 = yes, 0 = no): ";
   if (!(cin >> preemptive) || (preemptive != 0 && preemptive != 1)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Error: enter 1 or 0.\n";
    return;
}
cin.ignore(10000, '\n');

    // Convert the menu number to the enum
    SchedulerType schedulerType = (type == 1) ? SchedulerType::PRIORITY
                                              : SchedulerType::AGING_PRIORITY;

    // Aging scheduler needs two extra settings
    int interval = 5, step = 1;
    if (schedulerType == SchedulerType::AGING_PRIORITY) {
        cout << "Aging interval: ";
        if (!(cin >> interval) || interval < 1) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Error: invalid aging interval.\n";
            return;
        }
        cin.ignore(10000, '\n');

        cout << "Aging step (1 or more): ";
        if (!(cin >> step) || step < 1) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Error: invalid aging step.\n";
            return;
        }
        cin.ignore(10000, '\n');
    }

    string error;
    if (!createScheduler(schedulerType, name, preemptive == 1, interval, step, error)) {
        cout << error << "\n";
        return;
    }
    cout << schedulerTypeToString(schedulerType) << " scheduler created with ID "
              << nextSchedulerId - 1 << ".\n";
}

bool OperatingSystem::createScheduler(SchedulerType type, const string& name, bool preemptive,
                                      int agingInterval, int agingStep, string& error) {
    if (schedulerCount >= MAX_SCHEDULERS) {
        error = "System full: cannot create more schedulers.";
        return false;
    }
    if (name.empty()) {
        error = "Error: name cannot be empty.";
        return false;
    }
    if (type == SchedulerType::PRIORITY) {
        schedulers[schedulerCount++] = new PriorityScheduler(
            nextSchedulerId, name, "Priority scheduling", preemptive);
    } else {
        if (agingInterval < 1) { error = "Error: invalid aging interval."; return false; }
        if (agingStep < 1)     { error = "Error: invalid aging step.";     return false; }
        schedulers[schedulerCount++] = new AgingPriorityScheduler(
            nextSchedulerId, name, "Priority scheduling with aging",
            preemptive, agingInterval, agingStep);
    }
    nextSchedulerId++;   // the ID counter moves only after a successful creation
    return true;
}

// Menu option 2: asks for the process data, checks rules R1 and R2, then creates the process.
void OperatingSystem::addProcess() {
    // C3: do not create anything when the array is full
    if (processCount >= MAX_PROCESSES) {
        cout << "System full: cannot create more processes.\n";
        return;
    }

    string name;
    int arrival, burst, priority, memory, classChoice;

    // Read every value; if any input is wrong we stop and return to the menu (C4)
    cout << "Process name: ";
    getline(cin, name);
    if (name.empty()) {
        cout << "Error: name cannot be empty.\n";
        return;
    }
cout << "Arrival time (0 or more): ";
if (!(cin >> arrival)) { cin.clear(); cin.ignore(10000, '\n'); cout << "Error: invalid input.\n"; return; }
cout << "Burst time (1 to 50): ";
if (!(cin >> burst)) { cin.clear(); cin.ignore(10000, '\n'); cout << "Error: invalid input.\n"; return; }
cout << "Priority (1 to 10, 1 is the highest): ";
if (!(cin >> priority)) { cin.clear(); cin.ignore(10000, '\n'); cout << "Error: invalid input.\n"; return; }
cout << "Memory in KB (16 to 512): ";
if (!(cin >> memory)) { cin.clear(); cin.ignore(10000, '\n'); cout << "Error: invalid input.\n"; return; }
cout << "Class (1 = Interactive, 2 = Batch, 3 = System): ";
if (!(cin >> classChoice) || classChoice < 1 || classChoice > 3) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Error: invalid class.\n";
    return;
}
cin.ignore(10000, '\n');

    // Convert the menu number to the enum, then check the rules and create
    ProcessClass processClass = stringToProcessClass(to_string(classChoice));
    string error;
    if (!addProcess(name, arrival, burst, priority, memory, processClass, error)) {
        cout << error << "\n";
        return;
    }
    cout << "Process created with ID " << nextProcessId - 1 << ".\n";
}

bool OperatingSystem::addProcess(const string& name, int arrival, int burst, int priority,
                                 int memoryKB, ProcessClass processClass, string& error) {
    if (processCount >= MAX_PROCESSES) {
        error = "System full: cannot create more processes.";
        return false;
    }
    if (!validateProcess(name, arrival, burst, priority, memoryKB, getReservedMemory(), error))
        return false;
    processes[processCount++] = new Process(nextProcessId, name, arrival, burst,
                                            priority, memoryKB, processClass);
    nextProcessId++;   // the ID counter moves only after a successful creation
    return true;
}

// Menu option 3: makes the chosen scheduler the active one (R3).
void OperatingSystem::selectScheduler() {
    int id;
    cout << "Scheduler ID: ";
if (!(cin >> id)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Error: invalid input.\n";
    return;
}
cin.ignore(10000, '\n');

    Scheduler* scheduler = findScheduler(id);
    // C2: the ID does not exist
    if (scheduler == nullptr) {
        cout << "Scheduler with ID " << id << " not found.\n";
        return;
    }

    selectSchedulerById(id);   // only one scheduler is active at a time
    cout << "Active scheduler is now: " << scheduler->getName() << ".\n";
}

bool OperatingSystem::selectSchedulerById(int schedulerId) {
    Scheduler* scheduler = findScheduler(schedulerId);
    if (scheduler == nullptr) return false;
    activeScheduler = scheduler;
    return true;
}

// Menu option 5: brings the simulation back to its start.
// The processes themselves are NOT deleted, only returned to their first values.
void OperatingSystem::resetSimulation() {
    // Every process goes back to NEW, full remaining time and original priority
    for (int i = 0; i < processCount; i++) processes[i]->reset();

    // The timeline entries belong to the controller, so they are deleted here
    for (int i = 0; i < timelineCount; i++) {
        delete timeline[i];
        timeline[i] = nullptr;
    }
    timelineCount = 0;

    // Empty the ready queue. Using -= removes only the pointers; the queue never deletes processes.
    while (!readyQueue.isEmpty()) {
        readyQueue -= readyQueue.at(readyQueue.getCount() - 1);
    }

    events.clear();
    currentTick = 0;    // time starts again from 0
    nextEntryId = 1;    // entry IDs start again from 1 so the same input gives the same results
}

// Menu option 6: prints every process using displayProcess().
void OperatingSystem::viewProcesses() const {
    if (processCount == 0) {
        cout << "No processes yet.\n";
        return;
    }
    for (int i = 0; i < processCount; i++) processes[i]->displayProcess();
}

// Menu option 7: prints the ready queue using the overloaded operator<<.
void OperatingSystem::viewReadyQueue() const {
    cout << readyQueue;
}

// Menu option 8: prints every GanttEntry using the overloaded operator<<.
void OperatingSystem::viewTimeline() const {
    if (timelineCount == 0) {
        cout << "Timeline is empty.\n";
        return;
    }
    for (int i = 0; i < timelineCount; i++) {
        cout << *timeline[i] << "\n";   // *timeline[i] is the object, not the pointer
    }
}

// Menu option 9: sends every scheduler to a function that takes const Scheduler*.
// This is the controller function that works through base class pointers.
static void showSchedulerDetails(const Scheduler* s) {
    if (s != nullptr) s->displayInfo();
}

void OperatingSystem::displayAllSchedulers() const {
    if (schedulerCount == 0) {
        cout << "No schedulers.\n";
        return;
    }

    for (int i = 0; i < schedulerCount; i++)
        showSchedulerDetails(schedulers[i]);
}






// ==========================================
// Run Simulation
// ==========================================

void OperatingSystem::runSimulation(int ticks)
{
    // Check if an active scheduler exists
    if (activeScheduler == nullptr)
    {
        cout << "No active scheduler!" << endl;
        return;
    }

    // Check if all processes are already finished
    bool allFinished = true;

    for (int i = 0; i < processCount; i++)
    {
        if (processes[i]->getState() != ProcessState::TERMINATED)
        {
            allFinished = false;
            break;
        }
    }

    if (processCount == 0 && ticks == 0)
    {
        cout << "No processes to run." << endl;
        return;
    }

    int executedTicks = 0;

    // Run for the given ticks, or until all processes finish
    while ((ticks == 0 && !allFinished) ||
           (ticks > 0 && executedTicks < ticks))
    {
        // 1. ADMIT PHASE
        // Move arrived NEW processes to the ready queue
        for (int i = 0; i < processCount; i++)
        {
            if (processes[i]->getArrivalTime() <= currentTick &&
                processes[i]->getState() == ProcessState::NEW)
            {
                processes[i]->setState(ProcessState::READY);
                readyQueue += processes[i];
                record(EventType::ADMITTED, processes[i]->getProcessId());
            }
        }

        // 2. CHOOSE PHASE
        // Find the currently running process
        Process* runningProcess = nullptr;

        for (int i = 0; i < processCount; i++)
        {
            if (processes[i]->getState() == ProcessState::RUNNING)
            {
                runningProcess = processes[i];
                break;
            }
        }

        // Select a process if CPU is idle or scheduler is preemptive
        if (runningProcess == nullptr ||
            activeScheduler->isPreemptive())
        {
            // Return the running process to the ready queue
            if (runningProcess != nullptr)
            {
                runningProcess->setState(ProcessState::READY);
                readyQueue += runningProcess;
            }

            // Remember priorities so that aging can be reported
            std::vector<int> before;
            for (int i = 0; i < readyQueue.getCount(); i++)
                before.push_back(readyQueue.at(i)->getPriority());

            // Ask scheduler to select the next process
            Process* selectedProcess =
                activeScheduler->selectNext(readyQueue, currentTick);

            std::vector<Candidate> candidates;
            for (int i = 0; i < readyQueue.getCount(); i++)
            {
                Process* p = readyQueue.at(i);
                if (p->getPriority() != before[i])
                    record(EventType::AGED, p->getProcessId(), before[i], p->getPriority());
                candidates.push_back({p->getProcessId(), p->getPriority(), p->getArrivalTime()});
            }

            if (selectedProcess != nullptr)
            {
                readyQueue -= selectedProcess;
                selectedProcess->setState(ProcessState::RUNNING);
                if (selectedProcess != runningProcess)
                    record(EventType::SELECTED, selectedProcess->getProcessId(), 0, 0, candidates);
            }

            // Mark the old entry as preempted if another process is selected
            if (runningProcess != nullptr &&
                selectedProcess != nullptr &&
                selectedProcess != runningProcess)
            {
                for (int i = timelineCount - 1; i >= 0; i--)
                {
                    if (timeline[i]->getProcess() == runningProcess &&
                        timeline[i]->getStatus() == EntryStatus::RUNNING)
                    {
                        timeline[i]->markPreempted();
                        record(EventType::PREEMPTED, runningProcess->getProcessId());
                        break;
                    }
                }
            }

            runningProcess = selectedProcess;
        }

        // 3. RUN PHASE
        // Execute one tick and update the Gantt timeline
        if (runningProcess != nullptr)
        {
            // Check if the last entry can be extended
            bool canExtend =
                timelineCount > 0 &&
                timeline[timelineCount - 1]->getProcess() == runningProcess &&
                timeline[timelineCount - 1]->getSlice().getEndTick() == currentTick;

            // Check timeline capacity before executing a new entry
            if (!canExtend && timelineCount >= MAX_TIMELINE_ENTRIES)
            {
                cout << "Timeline is full!" << endl;
                return;
            }

            runningProcess->runOneTick();

            if (canExtend)
            {
                // Extend the previous entry
                timeline[timelineCount - 1]->extendTo(currentTick + 1);
            }
            else
            {
                // Create a new Gantt entry
                timeline[timelineCount] = new GanttEntry(
                    nextEntryId++,
                    runningProcess,
                    activeScheduler,
                    TimeSlice(currentTick, currentTick + 1)
                );

                timelineCount++;
            }
        }

        // 4. FINISH PHASE
        // Check if the running process has finished
        if (runningProcess != nullptr &&
            runningProcess->getRemainingTime() == 0)
        {
            runningProcess->setState(ProcessState::TERMINATED);

            // Record the finish time
            runningProcess->setFinishTime(currentTick + 1);

            // Mark the last Gantt entry as finished
            timeline[timelineCount - 1]->markFinished();
            record(EventType::FINISHED, runningProcess->getProcessId());
        }

        // Update simulation time
        currentTick++;
        executedTicks++;

        // Check again if all processes have finished
        allFinished = true;

        for (int i = 0; i < processCount; i++)
        {
            if (processes[i]->getState() != ProcessState::TERMINATED)
            {
                allFinished = false;
                break;
            }
        }
    }
}


// ==========================================
// Compare Schedulers
// ==========================================

void OperatingSystem::compareSchedulers()
{
    // Get the two Scheduler IDs
    int firstId, secondId;

    cout << "Enter first Scheduler ID: ";
    if (!(cin >> firstId))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: invalid input." << endl;
        return;
    }

    cout << "Enter second Scheduler ID: ";
    if (!(cin >> secondId))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: invalid input." << endl;
        return;
    }
    cin.ignore(10000, '\n');

    SimulationMetrics first, second;

    // Validate selection and run both simulations
    if (!compareSchedulers(firstId, secondId, first, second))
    {
        cout << "Invalid scheduler selection!" << endl;
        return;
    }

    Scheduler* firstScheduler = findScheduler(firstId);
    Scheduler* secondScheduler = findScheduler(secondId);

    // Display comparison
    cout << "\n===== Scheduler Comparison =====\n";

    // Print both results side by side
    cout << left << setw(22) << "Measure"
         << setw(24) << (firstScheduler->getName() + " (ID " + to_string(firstId) + ")")
         << secondScheduler->getName() << " (ID " << secondId << ")" << endl;
    cout << setw(22) << "Avg waiting time"
         << setw(24) << first.avgWaiting << second.avgWaiting << endl;
    cout << setw(22) << "Avg turnaround time"
         << setw(24) << first.avgTurnaround << second.avgTurnaround << endl;
    cout << setw(22) << "CPU utilisation (%)"
         << setw(24) << first.cpuUtilization << second.cpuUtilization << endl;
    cout << setw(22) << "Preemptions"
         << setw(24) << first.preemptions << second.preemptions << endl;
    cout << right;
}

bool OperatingSystem::compareSchedulers(int firstId, int secondId,
                                        SimulationMetrics& first, SimulationMetrics& second)
{
    Scheduler* firstScheduler = findScheduler(firstId);
    Scheduler* secondScheduler = findScheduler(secondId);

    if (firstScheduler == nullptr ||
        secondScheduler == nullptr ||
        firstScheduler == secondScheduler)
    {
        return false;
    }

    // Remember the user's active scheduler so we can restore it
    Scheduler* previousScheduler = activeScheduler;

    resetSimulation();
    activeScheduler = firstScheduler;
    runSimulation(0);
    first = computeMetrics();

    resetSimulation();
    activeScheduler = secondScheduler;
    runSimulation(0);
    second = computeMetrics();

    resetSimulation();
    activeScheduler = previousScheduler;
    return true;
}

SimulationMetrics OperatingSystem::computeMetrics() const
{
    SimulationMetrics m;
    double totalWaiting = 0;
    double totalTurnaround = 0;

    for (int i = 0; i < processCount; i++)
    {
        if (processes[i]->getState() == ProcessState::TERMINATED)
        {
            totalWaiting += processes[i]->calculateWaiting();
            totalTurnaround += processes[i]->calculateTurnaround();
            m.completed++;
        }
    }

    if (m.completed > 0)
    {
        m.avgWaiting = totalWaiting / m.completed;
        m.avgTurnaround = totalTurnaround / m.completed;
    }

    int busyTicks = 0;

    for (int i = 0; i < timelineCount; i++)
    {
        busyTicks += timeline[i]->getSlice().getDuration();

        if (timeline[i]->getStatus() == EntryStatus::PREEMPTED)
            m.preemptions++;

        if (i > 0 && timeline[i]->getProcess() != timeline[i - 1]->getProcess())
            m.contextSwitches++;
    }

    m.totalTicks = currentTick;

    if (currentTick > 0)
        m.cpuUtilization = (double)busyTicks / currentTick * 100;

    return m;
}

// ---- Read-only access ----
int OperatingSystem::getCurrentTick() const { return currentTick; }
int OperatingSystem::getTotalMemory() const { return totalMemoryKB; }

int OperatingSystem::getReservedMemory() const
{
    int reserved = 0;
    for (int i = 0; i < processCount; i++) reserved += processes[i]->getMemoryKB();
    return reserved;
}

int OperatingSystem::getProcessCount() const { return processCount; }

const Process* OperatingSystem::getProcessAt(int index) const
{
    return (index >= 0 && index < processCount) ? processes[index] : nullptr;
}

int OperatingSystem::getSchedulerCount() const { return schedulerCount; }

const Scheduler* OperatingSystem::getSchedulerAt(int index) const
{
    return (index >= 0 && index < schedulerCount) ? schedulers[index] : nullptr;
}

const Scheduler* OperatingSystem::getActiveScheduler() const { return activeScheduler; }
const ReadyQueue& OperatingSystem::getReadyQueue() const { return readyQueue; }
int OperatingSystem::getTimelineCount() const { return timelineCount; }

const GanttEntry* OperatingSystem::getTimelineEntry(int index) const
{
    return (index >= 0 && index < timelineCount) ? timeline[index] : nullptr;
}

// ---- Event log ----
void OperatingSystem::record(EventType type, int processId, int oldPriority, int newPriority,
                             const std::vector<Candidate>& candidates)
{
    SimEvent e{currentTick, type, processId, oldPriority, newPriority, candidates, {}};
    for (int i = 0; i < readyQueue.getCount(); i++)
        e.queue.push_back(readyQueue.at(i)->getProcessId());
    events.push_back(e);
}

const std::vector<SimEvent>& OperatingSystem::getEvents() const { return events; }

// ---- Validation, edit and remove ----
bool OperatingSystem::validateProcess(const string& name, int arrival, int burst, int priority,
                                      int memoryKB, int memoryOfOthers, string& error) const
{
    if (name.empty()) {
        error = "Error: name cannot be empty.";
        return false;
    }
    // R1: valid process (all the ranges from the project)
    if (burst < 1 || burst > 50 || arrival < 0 ||
        priority < 1 || priority > 10 || memoryKB < 16 || memoryKB > 512) {
        error = "Error: invalid process values (R1).";
        return false;
    }
    // R2: a reset makes every process alive again, so all of them must fit together
    if (memoryOfOthers + memoryKB > totalMemoryKB) {
        error = "Error: not enough memory. Used " + to_string(memoryOfOthers)
              + " KB of " + to_string(totalMemoryKB) + " KB (R2).";
        return false;
    }
    return true;
}

int OperatingSystem::indexOfProcess(int processId) const
{
    for (int i = 0; i < processCount; i++)
        if (processes[i]->getProcessId() == processId) return i;
    return -1;
}

bool OperatingSystem::removeProcess(int processId, string& error)
{
    const int index = indexOfProcess(processId);
    if (currentTick != 0) { error = "Reset the simulation before removing a process."; return false; }
    if (index < 0)        { error = "Process not found."; return false; }

    delete processes[index];
    for (int i = index; i < processCount - 1; i++) processes[i] = processes[i + 1];
    processes[--processCount] = nullptr;
    return true;
}

bool OperatingSystem::editProcess(int processId, const string& name, int arrival, int burst,
                                  int priority, int memoryKB, ProcessClass processClass,
                                  string& error)
{
    const int index = indexOfProcess(processId);
    if (currentTick != 0) { error = "Reset the simulation before editing a process."; return false; }
    if (index < 0)        { error = "Process not found."; return false; }
    if (!validateProcess(name, arrival, burst, priority, memoryKB,
                         getReservedMemory() - processes[index]->getMemoryKB(), error))
        return false;

    Process* replacement = new Process(processId, name, arrival, burst,
                                       priority, memoryKB, processClass);
    delete processes[index];
    processes[index] = replacement;
    return true;
}
