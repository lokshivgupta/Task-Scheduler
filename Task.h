/**
 Name: Lokshiv Gupta
Id: 100408379
Instructor: Bita Shadgar
Section: 001
*/
#include<iostream>
#include<string>
using namespace std;

#ifndef TASK_H
#define TASK_H

class TaskScheduler;
class Task{
    public:
        Task(string taskID, string desc, string priority, string dep);
        void display();
        string getTaskID();
        string getPriority();
        string getDependency();
        string getDescription();
        int getEffectivePriority(TaskScheduler* schedule);
    private:
        string taskID;
        string description;
        string priority;
        string dependency;
};

#endif