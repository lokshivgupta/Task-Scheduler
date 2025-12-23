/**
 Name: Lokshiv Gupta
Id: 100408379
Instructor: Bita Shadgar
Section: 001
*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "TaskScheduler.h"
#include "Task.h"
#include "TaskIterator.h"

using namespace std;

void saveTasksToFile(TaskScheduler& scheduler, const string& filename) {
    ofstream outFile(filename);
    if (!outFile) {
        cout << "Error opening file for writing.\n";
        return;
    }

    // Save tasks to do
    TaskIterator<Task> it(scheduler.getTaskList().getHead());
    while (it.hasNext()) {
        Task* t = it.next();
        outFile << t->getTaskID() << "," 
                << t->getDescription() << "," 
                << t->getPriority() << ","  
                << t->getDependency() 
                << "\n";
    }

    outFile.close();
    cout << "Tasks saved to " << filename << "\n";
}

void loadTasksFromFile(TaskScheduler& scheduler, const string& filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "Error opening file for reading.\n";
        return;
    }

    string line;
    while (getline(inFile, line)) {
        stringstream ss(line);
        string id, desc, priority, dep, deadlineStr;

        getline(ss, id, ',');
        getline(ss, desc, ',');
        getline(ss, priority, ',');
        getline(ss, deadlineStr, ',');
        getline(ss, dep, ',');

        int deadline = stoi(deadlineStr);

        Task task(id, desc, priority,dep);
        scheduler.addTask(task);
    }

    inFile.close();
    cout << "Tasks loaded from " << filename << "\n";
}

int main() {
    TaskScheduler scheduler;
    int choice;

    do {
        cout << "\n--- Task Scheduler Menu ---\n";
        cout << "1. Add a task\n";
        cout << "2. Delete a task by ID\n";
        cout << "3. Display all tasks\n";
        cout << "4. Schedule next task\n";
        cout << "5. Check cyclic dependencies\n";
        cout << "6. Save tasks to file\n";
        cout << "7. Load tasks from file\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // clear newline

        if (!(cin >> choice)) {          
        cout << "Invalid input! Try again.\n";
        cin.clear();                   
        cin.ignore(1000, '\n');        
        continue;                      
    }

    cin.ignore(1000, '\n');            


        switch (choice) {
            case 1: {
                string id, desc, dep, priorityStr;
                int deadline;
                cout << "Enter task ID: ";
                getline(cin, id);
                cout << "Enter description: ";
                getline(cin, desc);
                cout << "Enter priority (number or expression): ";
                getline(cin, priorityStr);
                cout << "Enter dependency task ID (or leave empty): ";
                getline(cin, dep);

                Task task(id, desc, priorityStr, dep);
                scheduler.addTask(task);
                break;
            }

            case 2: {
                string id;
                cout << "Enter task ID to delete: ";
                getline(cin, id);
                scheduler.removeTask(id);
                break;
            }

            case 3:
                scheduler.displayAll();
                break;

            case 4:
                scheduler.scheduleNextTask();
                break;

            case 5:
                scheduler.checkCyclicDependencies();
                break;

            case 6: {
                string filename;
                cout << "Enter filename to save tasks: ";
                getline(cin, filename);
                saveTasksToFile(scheduler, filename);
                break;
            }

            case 7: {
                string filename;
                cout << "Enter filename to load tasks: ";
                getline(cin, filename);
                loadTasksFromFile(scheduler, filename);
                break;
            }

            case 8:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 8);

    return 0;
}
