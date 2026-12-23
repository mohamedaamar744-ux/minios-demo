/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#include "GanttEntry.h"
#include "Process.h"
#include "Scheduler.h"

int GanttEntry::totalEntries = 0; // Counts all GanttEntry objects.

GanttEntry::GanttEntry()
    : entryId(0),
      process(nullptr),
      scheduler(nullptr),
      slice(),
      status(EntryStatus::RUNNING)
{
    totalEntries++;
}

// Copies the TimeSlice and stores Process and Scheduler addresses.
GanttEntry::GanttEntry(int entryId, Process* process,
                       Scheduler* scheduler, const TimeSlice& slice,
                       EntryStatus status)
    : entryId(entryId),
      process(process),
      scheduler(scheduler),
      slice(slice),
      status(status)
{
    totalEntries++;
}

// No delete is needed because Process and Scheduler are not owned by this class.
GanttEntry::~GanttEntry()
{
}

int GanttEntry::getEntryId() const
{
    return entryId;
}

// Returns the address of the Process without copying it.
Process* GanttEntry::getProcess() const
{
    return process;
}

// Returns the address of the Scheduler without copying it.
Scheduler* GanttEntry::getScheduler() const
{
    return scheduler;
}

// Returns the TimeSlice without making a copy.
const TimeSlice& GanttEntry::getSlice() const
{
    return slice;
}

EntryStatus GanttEntry::getStatus() const
{
    return status;
}

// Returns the shared counter.
int GanttEntry::getTotalEntries()
{
    return totalEntries;
}

void GanttEntry::setEntryId(int entryId)
{
    this->entryId = entryId;
}

void GanttEntry::setProcess(Process* process)
{
    this->process = process;
}

void GanttEntry::setScheduler(Scheduler* scheduler)
{
    this->scheduler = scheduler;
}

// Copies the given TimeSlice into this object.
void GanttEntry::setSlice(const TimeSlice& slice)
{
    this->slice = slice;
}

void GanttEntry::setStatus(EntryStatus status)
{
    this->status = status;
}

int GanttEntry::calculateDuration() const
{
    return slice.getDuration();
}

void GanttEntry::extendTo(int endTick)
{
    slice.setEndTick(endTick);
}

void GanttEntry::markFinished()
{
    status = EntryStatus::FINISHED;
}

void GanttEntry::markPreempted()
{
    status = EntryStatus::PREEMPTED;
}

// Checks if both entries have the same Process and TimeSlice.
bool GanttEntry::operator==(const GanttEntry& other) const
{
    return process == other.process &&
           slice == other.slice;
}

// Checks which entry has a longer duration.
bool GanttEntry::operator>(const GanttEntry& other) const
{
    return calculateDuration() > other.calculateDuration();
}

// Prints Gantt entry details.
ostream& operator<<(ostream& os, const GanttEntry& entry)
{
    os << "P" << entry.process->getProcessId() << " "
       << entry.process->getName() << " "
       << entry.slice.toString() << " "
       << entryStatusToString(entry.status) << " by "
       << entry.scheduler->getName();

    return os;
}
