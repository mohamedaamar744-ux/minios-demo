/*Team Members:
   Ahmed Samer Mahmoud Elmalky - 78250005
   Yara Mohamed Helmi - 78250328
   Hana Ahmed Abd Elmonem - 78250280
   Mohamed Ammar Mansour - 78250230
   Habiba Fadi Mohamed - 78250075
*/

#include<iostream>
#include "core/OperatingSystem.h"
using namespace std;

void displayMenu();
bool readInt(const string& prompt, int& value);
int main()
{
OperatingSystem os;
int choice;
do
{
   displayMenu();
   if (!readInt("Enter your choice: ", choice))
      choice = 0;          // invalid input is treated as 0
   if (cin.eof())
      break;               // no more input
   switch(choice)
   {
    case 1:
      os.createScheduler();
      break;
    case 2:
      os.addProcess();
      break;
    case 3:
      os.selectScheduler();
      break;
    case 4:
    {
      int ticks;
      if (readInt("Number of ticks (0 = run all): ", ticks) && ticks >= 0)
      {
        os.runSimulation(ticks);
        cout << "Simulation run finished.\n";
      }
      else
        cout << "Error: enter 0 or a positive number.\n";
      break;
    }
    case 5:
      os.resetSimulation();
      cout << "Simulation reset.\n";
      break;
    case 6:
      os.viewProcesses();
      break;
    case 7:
      os.viewReadyQueue();
      break;
    case 8:
      os.viewTimeline();
      break;
    case 9:
      os.displayAllSchedulers();
      break;
    case 10:
      os.compareSchedulers();
      break;
    case 11:
      cout<<"Goodbye!\nExiting CNU's OS Simulator...\n"; 
      break;        
    default:
      cout<<"Invalid choice. Please select a number between 1 and 11.\n";
   }

}while(choice!=11);
return 0;
}

void displayMenu()
{
cout<<"===============================CNU OS SIMULATOR===============================\n";
cout<<"[1] Create a Scheduler\n";
cout<<"[2] Add a Process\n";
cout<<"[3] Select Active Scheduler\n";
cout<<"[4] Run Simulation\n";
cout<<"[5] Reset Simulation\n";
cout<<"[6] View Processes\n";
cout<<"[7] View Ready Queue\n";
cout<<"[8] View Timeline\n";
cout<<"[9] View All Schedulers\n";
cout<<"[10] Compare Two Schedulers\n";
cout<<"[11] Exit\n";
cout<<"==============================================================================\n";
}
// Reads one integer. Returns false if the input is not a number.
bool readInt(const string& prompt, int& value)
{
    cout << prompt;
    if (!(cin >> value))
    {
        if (!cin.eof())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
        }
        return false;
    }
    cin.ignore(10000, '\n');
    return true;
}
