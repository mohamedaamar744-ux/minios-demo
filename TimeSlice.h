/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/
#ifndef TIMESLICE_H
#define TIMESLICE_H
#include<string>
using namespace std;

// Represents a time interval [startTick, endTick) on the CPU
class TimeSlice 
{
private:    
    int startTick;
    int endTick;
public:
TimeSlice();
TimeSlice(int startTick,int endTick);
int getStartTick() const;
int getEndTick()const;
void setStartTick(int startTick);
void setEndTick(int endTick);
int getDuration()const;  // Returns the duration of the time slice (endTick - startTick)
bool isValid()const;  // Checks if startTick >= 0 and endTick > startTick
string toString()const;  // Returns formatted string representation of the Ticks interval
bool operator==(const TimeSlice& other)const;  // Compares two TimeSlice objects for equality
};
#endif