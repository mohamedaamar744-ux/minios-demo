/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/
#ifndef READYQUEUE_H
#define READYQUEUE_H
#include <iostream>
#include<string>
class Process ;
using namespace std;
class ReadyQueue
{
private:
    string queueName;
    Process** items; // Dynamic array of pointers to process objects
    int count;
    int capacity; // Maximum capacity of dynamic array

public:
    ReadyQueue();
    ReadyQueue(string queueName);
    ReadyQueue(const ReadyQueue& other);
    ReadyQueue& operator=(const ReadyQueue& other);
    ~ReadyQueue();

    bool addProcess(Process*);//add process and returns false if the pointer is null or already exists
    bool removeProcess(Process*);// remove process and returns false if the process is not found

    // Operator overloading
   ReadyQueue & operator+=(Process*);
  ReadyQueue & operator-=(Process*);

    bool contains(const Process* P) const;
    bool isEmpty() const;
    int getCount() const;
    Process* at(int index) const;//Returns the process at the given index

    friend ostream& operator<<(ostream& os, const ReadyQueue& q);
};

#endif


