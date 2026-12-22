/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/
#include <iostream>
#include "ReadyQueue.h"
#include "Process.h"
#include "Enums.h"
using namespace std;
ReadyQueue::ReadyQueue()
{
    queueName = "ReadyQueue";
    count = 0;
    capacity = 2;

    items = new Process*[capacity];

    for (int i = 0; i < capacity; i++)
    {
        items[i] = nullptr;
    }
}

ReadyQueue::ReadyQueue(string queueName)
{
    this->queueName = queueName;
    count = 0;
    capacity = 2;

    items = new Process*[capacity];

    for (int i = 0; i < capacity; i++)
    {
        items[i] = nullptr;
    }
}
// Does not create copies of the Process objects.
ReadyQueue::ReadyQueue(const ReadyQueue& other)
{
    queueName = other.queueName;
    count = other.count;
    capacity = other.capacity;

    items = new Process*[capacity];

    for (int i = 0; i < count; i++)
    {
        items[i] = other.items[i];
    }

    for (int i = count; i < capacity; i++)
    {
        items[i] = nullptr;
    }
}
// Copies another queue after checking self-assignment.
ReadyQueue& ReadyQueue::operator=(const ReadyQueue& other)
{
    if (this == &other)// this is a pointer to the current object.
        return *this;

    Process** newItems = new Process*[other.capacity];

    for (int i = 0; i < other.count; i++)
    {
        newItems[i] = other.items[i];
    }

    for (int i = other.count; i < other.capacity; i++)
    {
        newItems[i] = nullptr;
    }

    delete[] items;

    items = newItems;
    count = other.count;
    capacity = other.capacity;
    queueName = other.queueName;

    return *this;
}
// destructor to make Memory free
ReadyQueue::~ReadyQueue()
{
    delete[] items;
    items = nullptr;
}

// Doubles the capacity when the array becomes full and see if it valid 
bool ReadyQueue::addProcess(Process* p)
{
    if (p == nullptr)
        return false;

    if (contains(p))
        return false;

    if (count == capacity)
    {
        int newCapacity = capacity * 2;

        Process** newItems = new Process*[newCapacity];

        for (int i = 0; i < count; i++)
        {
            newItems[i] = items[i];
        }

        for (int i = count; i < newCapacity; i++)
        {
            newItems[i] = nullptr;
        }

        delete[] items;

        items = newItems;
        capacity = newCapacity;
    }

    items[count] = p;
    count++;

    return true;
}
//remove pointer object not process
bool ReadyQueue::removeProcess(Process* p)
{
    int index = -1;

    for (int i = 0; i < count; i++)
    {
        if (items[i] == p)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
        return false;

    for (int i = index; i < count - 1; i++)
        items[i] = items[i + 1];

    count--;
    items[count] = nullptr;

    return true;
}

// Checks whether a process pointer exists in the queue.
bool ReadyQueue::contains(const Process* P) const
{
    if (P == nullptr)
        return false;

    for (int i = 0; i < count; i++)
    {
        if (items[i] == P)
            return true;
    }

    return false;
}
bool ReadyQueue::isEmpty() const
{
    return count == 0;
}
int ReadyQueue::getCount() const
{
    return count;
}
// Returns the process pointer at the specified index and returns nullptr if the index is invalid
Process* ReadyQueue::at(int index) const
{
    if (index < 0 || index >= count)
    {
    return nullptr;
    }
    return items[index];
}
ReadyQueue& ReadyQueue::operator+=(Process* p)
{
    addProcess(p);

    return *this;
}
ReadyQueue& ReadyQueue::operator-=(Process* p)
{
    removeProcess(p);

    return *this;
}
ostream& operator<<(ostream& os, const ReadyQueue& q)
{
    os << "Name: " << q.queueName << endl;
    os << "Process Count: " << q.count << endl;
    os << "Capacity: " << q.capacity << endl;

    for (int i = 0; i < q.count; i++)
    {
        os << "Process :" << i + 1 << endl;
        os << "ID: " << q.items[i]->getProcessId() << endl;
        os << "Name: " << q.items[i]->getName() << endl;
        os << "State: " << processStateToString(q.items[i]->getState()) << endl;
        os << "Remaining Time: " << q.items[i]->getRemainingTime() << endl;
    }

    return os;
}