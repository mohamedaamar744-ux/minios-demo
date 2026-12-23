/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/
#ifndef GANTT_ENTRY_H
#define GANTT_ENTRY_H
#include <iostream>
#include <string>
#include "Enums.h"
#include "TimeSlice.h"

using namespace std;

// Forward declarations to prevent circular includes loops
class Process; 
class Scheduler; 
// class representing one block in the CPU Gantt chart
class GanttEntry { 
   // attributes of class
private:
    int entryId;
    // Non-owning pointer (aggregation)
    Process* process;  
    // Non-owning pointer (aggregation)     
    Scheduler* scheduler;   
    // Owned time range [startTick, endTick) (composition)
    TimeSlice slice;        
    EntryStatus status;
    static int totalEntries;

public:
    // Default constructor
    GanttEntry();
    // Parameterized constructor with default argument
    GanttEntry(int entryId, Process* process, Scheduler* scheduler,
               const TimeSlice& slice, EntryStatus status = EntryStatus::RUNNING);
    // Destructor (does not delete process or scheduler pointers,but cleans up entry resources)
    ~GanttEntry(); 

    // Getters
    int getEntryId() const;
    Process* getProcess() const;
    Scheduler* getScheduler() const;
    const TimeSlice& getSlice() const;
    EntryStatus getStatus() const;
    static int getTotalEntries();

    // Setters
    void setEntryId(int entryId);
    void setProcess(Process* process);
    void setScheduler(Scheduler* scheduler);
    void setSlice(const TimeSlice& slice);
    void setStatus(EntryStatus status);

    // methods for slice duration and state updates

    // Returns slice duration
    int calculateDuration() const;
    // Extends slice end tick
    void extendTo(int endTick);
    // Marks entry as FINISHED
    void markFinished();
    // Marks entry as PREEMPTED
    void markPreempted();
    // operator overloading

    // True if same process and equal slice
    bool operator==(const GanttEntry& other) const;
    // True if this duration is greater than other
    bool operator>(const GanttEntry& other) const;
    // Prints Gantt entry details
    friend ostream& operator<<(ostream& os, const GanttEntry& entry);
};

#endif
