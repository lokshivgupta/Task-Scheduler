/**
 Name: Lokshiv Gupta
Id: 100408379
Instructor: Bita Shadgar
Section: 001
*/
#include<iostream>
#include<list>
#include"TaskScheduler.h"
#include "Task.h"
using namespace std;
#ifndef TASKLIST_H
#define TASKLIST_H

template<typename T>
struct Node{
    T task;
    Node* prev;
    Node* next;

    Node(T task): task(task){
        prev = nullptr ;
        next = nullptr;
    }
};

template<typename T>
class TaskList{
    public:
        TaskList(): head(nullptr), tail(nullptr) {}
        ~TaskList();
        Node<T>*getHead();
        void insertTask(T task, TaskScheduler* scheduler);
        void deleteTask(string taskID);
        void findTask(string taskID);
    private:
        Node<T>* head;
        Node<T>*tail;
};


class TaskScheduler;
// template class TaskList<Task>;


template <typename T>
Node<T> *TaskList<T>::getHead()
{
    return head;
}
template<typename T>
TaskList<T>:: ~TaskList(){
    Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* next = current->next;
            delete current;
            current = next;
        }
}

template <typename T>
void TaskList<T>::insertTask(T task, TaskScheduler* scheduler)
{
    Node<T> *newNode = new Node<T>(task);

    if (head == nullptr)
    {
        head = tail = newNode;
    }
    Node<T> *current = head;
    while (current != nullptr && task.getEffectivePriority(scheduler) >= current->task.getEffectivePriority(scheduler))
    {
        current = current->next;
    }
    if (current == head)
    {
        head->prev = newNode;
        newNode->next = head;
        newNode->prev = nullptr;
        head = newNode;
    }
    else if (current == nullptr)
    {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
        newNode->next = nullptr;
    }
    else
    {
        newNode->next = current;
        newNode->prev = current->prev;
        current->prev->next = newNode;
        current->prev = newNode;
    }
}
template <typename T>
void TaskList<T>::deleteTask(string taskID)
{
    Node<T> *current = head;
    Node<T> *nodeToDelete = nullptr;

    while (current != nullptr)
    {
        if (current->task.getTaskID() == taskID)
        {
            nodeToDelete = current;
            break;
        }
        current = current->next;
    }
    if (nodeToDelete == nullptr)
    {
        return;
    }

    if (nodeToDelete == head)
    {
        head = head->next;
        if (head != nullptr)
        {
            head->prev = nullptr;
        }
        else
        {
            tail = nullptr;
        }
    }
    else if (nodeToDelete == tail)
    {
        tail = tail->prev;
        tail->next = nullptr;
    }
    else
    {
        nodeToDelete->prev->next = nodeToDelete->next;
        nodeToDelete->next->prev = nodeToDelete->prev;
    }
    delete nodeToDelete;
}

template <typename T>
void TaskList<T>::findTask(string taskID)
{
    Node<T> *current = head;
    bool found = false;
    Node<T> *toDisplay = nullptr;
    if (head == nullptr)
    {
        cout << "list is empty" << endl;
        return;
    }
    while (current != nullptr)
    {

        if (current->task.getTaskID() == taskID)
        {
            toDisplay = current;
            found = true;
            break;
        }
        current = current->next;
    }
    if (found)
    {
        toDisplay->task.display();
    }
    else
    {
        cout << "Task Not Found" << endl;
    }
}

#endif