/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#include "TimeSlice.h"

TimeSlice::TimeSlice()
    : startTick(0), endTick(0)
{
}

TimeSlice::TimeSlice(int startTick, int endTick)
    : startTick(startTick), endTick(endTick)
{
}

int TimeSlice::getStartTick() const
{
    return startTick;
}

int TimeSlice::getEndTick() const
{
    return endTick;
}

void TimeSlice::setStartTick(int startTick)
{
    this->startTick = startTick;
}

void TimeSlice::setEndTick(int endTick)
{
    this->endTick = endTick;
}

// Returns the duration of the time slice.
int TimeSlice::getDuration() const
{
    return endTick - startTick;
}

// Checks if the time interval is valid.
bool TimeSlice::isValid() const
{
    return startTick >= 0 && endTick > startTick;
}

// Returns the time interval as a string.
string TimeSlice::toString() const
{
    return "[" + to_string(startTick) + ", " +
           to_string(endTick) + ")";
}

// Checks if both time slices have the same start and end ticks.
bool TimeSlice::operator==(const TimeSlice& other) const
{
    return startTick == other.startTick &&
           endTick == other.endTick;
}
