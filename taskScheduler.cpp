/**
 Name: Lokshiv Gupta
Id: 100408379
Instructor: Bita Shadgar
Section: 001
*/
#include <iostream>
#include <list>
#include<queue>
#include<string>
#include"TaskIterator.h"
#include "TaskList.h"
using namespace std;

template <typename T> class TaskList;
template <typename T> struct Node;


void TaskScheduler:: addTask(Task task){
    taskList.insertTask(task,this);
}
void TaskScheduler :: removeTask(string taskID){
    taskList.deleteTask(taskID);
}
void TaskScheduler :: displayTask(string taskID){
    taskList.findTask(taskID);
}
void TaskScheduler :: displayAll(){
  TaskIterator<Task> it(taskList.getHead());

    if (!it.hasNext()) {
        std::cout << "No tasks to display.\n";
        return;
    }

    cout << "\nTasks to be done:\n";
    while (it.hasNext()) {
        Task* t = it.next();
        t->display();
    }
}

void TaskScheduler :: scheduleNextTask(){
    Node<Task>* current = taskList.getHead();
    if(!current){
        cout << "No Task To Schedule" << endl;
        return;
    }

    Node<Task>* nextTask = nullptr;
    while(current != nullptr){
        string depend = current->task.getDependency();
        bool dependencyDone = true;
        
        if(!depend.empty()){
            Node<Task>* check = taskList.getHead();
            while(check != nullptr){
                if(check->task.getDependency() == depend){
                    dependencyDone = false;
                    break;
                }
                check = check->next;

            }
        }
        if(dependencyDone){
            nextTask = current;
            break;
        }
        current = current->next;
    }
    if(!nextTask){
        cout << "No Task is ready to be Scheduled" << endl;
        return;
    }

    cout << "\n Next Task to Schedule";
    nextTask->task.display();

    completedTask.push(nextTask->task);
    taskList.deleteTask(nextTask->task.getTaskID());
}
void TaskScheduler::findDependentTasksUtil(const string& taskID, Node<Task>* head) {
    Node<Task>* current = head;
    while (current != nullptr) {
        if (current->task.getDependency() == taskID) {
            cout << current->task.getTaskID() << " depends on " << taskID << endl;
            findDependentTasksUtil(current->task.getTaskID(), head);
        }
        current = current->next;
    }
}

void TaskScheduler::findDependentTasks(const string& taskID) {
    Node<Task>* head = taskList.getHead();
    cout << "Tasks depending on " << taskID << ":\n";
    findDependentTasksUtil(taskID, head);
}
bool TaskScheduler::hasCycleUtil(Task* task, Node<Task>* head, Node<Task>* recStack) {
    if (!task) return false;

    Node<Task>* tmp = recStack;
    while (tmp != nullptr) {
        if (tmp->task.getTaskID() == task->getTaskID())
            return true;
        tmp = tmp->next;
    }
    Node<Task>* newNode = new Node<Task>(*task);
    newNode->next = recStack;
    recStack = newNode;

    string dep = task->getDependency();
    if (!dep.empty()) {
        Node<Task>* current = head;
        while (current != nullptr) {
            if (current->task.getTaskID() == dep) {
                if (hasCycleUtil(&(current->task), head, recStack))
                    return true;
            }
            current = current->next;
        }
    }
    recStack = recStack->next;
    delete newNode;

    return false;
}

bool TaskScheduler::checkCyclicDependencies() {
    Node<Task>* head = taskList.getHead();
    Node<Task>* current = head;

    while (current != nullptr) {
        if (hasCycleUtil(&(current->task), head, nullptr)) {
            cout << "Cyclic dependency detected!\n";
            return true;
        }
        current = current->next;
    }
    cout << " No cyclic dependencies found.\n";
    return false;
}

