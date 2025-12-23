/**
 Name: Lokshiv Gupta
Id: 100408379
Instructor: Bita Shadgar
Section: 001
*/
#ifndef TASKSCHEDULER_H
#define TASKSCHEDULER_H

#include <queue>
#include <string>
using namespace std;

#include "Task.h"
#include "TaskList.h"


template <typename T> class TaskList;
template <typename T> struct Node;

class TaskScheduler {
public:
    void addTask(Task task);
    void removeTask(const string taskID);
    void displayTask(const string taskID);
    void scheduleNextTask();
    void displayAll();
    void findDependentTasksUtil(const string& taskID, Node<Task>* head);
    void findDependentTasks(const string& taskID);
    bool hasCycleUtil(Task* task, Node<Task>* head, Node<Task>* recStack);
    bool checkCyclicDependencies();


    TaskList<Task>& getTaskList() { return taskList; }

private:
    TaskList<Task> taskList;
    queue<Task> completedTask;
};

#endif
