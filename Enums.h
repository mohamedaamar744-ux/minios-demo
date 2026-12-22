/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/
#ifndef ENUMS_H
#define ENUMS_H
#include<string>
using namespace std;

enum class ProcessState  // Represents the lifecycle state of a process
{
NEW,READY,RUNNING, TERMINATED,
};

enum class ProcessClass  // Represents the priority/type category of a process
{
INTERACTIVE, BATCH, SYSTEM
};
enum class SchedulerType  // Represents the available CPU scheduling algorithms
{
PRIORITY, AGING_PRIORITY 
};
enum class EntryStatus  // Represents the execution outcome of a Gantt chart timeline block
{
    RUNNING, PREEMPTED, FINISHED
};
inline string processStateToString(ProcessState state)  // Converts a ProcessState enum value to its string representation
{
    switch(state)
    {
        case ProcessState::NEW:
        return "NEW";
        case ProcessState::READY:
        return "READY";
        case ProcessState::RUNNING:
        return "RUNNING";
        case ProcessState::TERMINATED:
        return "TERMINATED";
        default:
        return "UNKNOWN";
    }
}
inline ProcessState stringToProcessState(const string& str)  // Converts a string or menu choice to a ProcessState enum value
{
    if (str == "NEW" || str == "1")
    return ProcessState::NEW;
    if (str == "READY" || str == "2")
    return ProcessState::READY;
    if (str == "RUNNING" || str == "3")
    return ProcessState::RUNNING;
    if (str == "TERMINATED" || str == "4")
    return ProcessState::TERMINATED;
    return ProcessState::NEW;  // Default fallback value if input does not match
}
inline string processClassToString(ProcessClass pClass)  // Converts a ProcessClass enum value to its string representation
{
    switch(pClass)
    {
        case ProcessClass::INTERACTIVE:
        return "INTERACTIVE";
        case ProcessClass::BATCH:
        return "BATCH";
        case ProcessClass::SYSTEM:
        return "SYSTEM";
        default:
        return "UNKNOWN";
    }
}
inline ProcessClass stringToProcessClass(const string& str)  // Converts a string or menu choice to a ProcessClass enum value
{
    if (str == "INTERACTIVE" || str == "1") 
    return ProcessClass::INTERACTIVE;
    if (str == "BATCH" || str == "2")
    return ProcessClass::BATCH;
    if (str == "SYSTEM" || str == "3")
    return ProcessClass::SYSTEM;
    return ProcessClass::INTERACTIVE;  // Default fallback value if input does not match
}
inline string schedulerTypeToString(SchedulerType type)  // Converts a SchedulerType enum value to its string representation
{
    switch (type) 
    {
        case SchedulerType::PRIORITY:
        return "PRIORITY";
        case SchedulerType::AGING_PRIORITY:
        return "AGING_PRIORITY";
        default:
        return "UNKNOWN";
    }
}
inline SchedulerType stringToSchedulerType(const string& str)  // Converts a string or menu choice to a SchedulerType enum value
{
    if (str == "PRIORITY" || str == "1")
    return SchedulerType::PRIORITY;
    if (str == "AGING_PRIORITY" || str == "2") 
    return SchedulerType::AGING_PRIORITY;
    return SchedulerType::PRIORITY;  // Default fallback value if input does not match
}
inline string entryStatusToString(EntryStatus status)  // Converts an EntryStatus enum value to its string representation
{
    switch (status)
    {
        case EntryStatus::RUNNING:   
        return "RUNNING";
        case EntryStatus::PREEMPTED:
        return "PREEMPTED";
        case EntryStatus::FINISHED:
        return "FINISHED";
        default:
        return "UNKNOWN";
    }
}
inline EntryStatus stringToEntryStatus(const string& str)  // Converts a string or menu choice to an EntryStatus enum value
{
    if (str == "RUNNING" || str == "1")
    return EntryStatus::RUNNING;
    if (str == "PREEMPTED" || str == "2")
    return EntryStatus::PREEMPTED;
    if (str == "FINISHED" || str == "3")
    return EntryStatus::FINISHED;
    return EntryStatus::RUNNING;  // Default fallback value if input does not match
}
#endif