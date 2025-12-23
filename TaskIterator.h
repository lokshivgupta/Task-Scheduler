/**
 Name: Lokshiv Gupta
Id: 100408379
Instructor: Bita Shadgar
Section: 001
*/
#include<iostream>
#include<string>
#include"Task.h"
#include "TaskList.h"
using namespace std;
#ifndef TASKITERATOR_H
#define TASKITERATOR_H

template<typename T>
class TaskIterator{
    public:
      TaskIterator(Node<T>*current);
      bool hasNext();
      void reset();
      T* next();
    private:
        Node<T>*current;
        Node<T>*head;
};


#endif
template<typename T>
TaskIterator<T>:: TaskIterator(Node<T>*current){
    this->current = current;
    head = current;
}
template<typename T>
bool TaskIterator<T>:: hasNext(){
    return current != nullptr;
}
template<typename T>
T* TaskIterator<T>:: next(){
    T* t =&( current->task);
    current = current->next;
    return t;
}
template<typename T>
void TaskIterator<T>:: reset(){
    current = head;
}