/**
 Name: Lokshiv Gupta
Id: 100408379
Instructor: Bita Shadgar
Section: 001
*/
#include "Task.h"
#include"TaskList.h"
#include <stack>
#include <vector>
#include<iostream>
#include<string>
using namespace std;


Task:: Task(string taskID, string desc, string priority, string dep){
    this->taskID = taskID;
    this->description = desc;
    this->priority = priority;
    this->dependency = dep;
}

string Task:: getPriority(){
    return priority;
}
string Task:: getTaskID(){
    return taskID;
}
void Task:: display(){
    cout << getTaskID() << "," << description << ", Priority: " << getPriority() << endl;
    if(!dependency.empty()){
        cout << "Depends on: " << dependency ;
    }
   cout << endl;
}

string Task:: getDependency(){
    return dependency;
}
string Task:: getDescription(){
    return description;
}
int Task::getEffectivePriority(TaskScheduler* scheduler) {

    bool isNumber = true;
    for (int i = 0; i < priority.length(); i++) {
        char c = priority[i];
        if ((c < '0' || c > '9') && c != '.') {
            isNumber = false;
            break;
        }
    }

    if (isNumber) {
        int result = 0;
        for (int i = 0; i < priority.length(); i++) {
            char c = priority[i];
            if (c >= '0' && c <= '9') {
                result = result * 10 + (c - '0');
            }
        }
        return result;
    }


    string expr = priority;
    int pos = -1;

    string keyword = "priority of ";
    for (int i = 0; i <= expr.length() - keyword.length(); i++) {
        bool match = true;
        for (int j = 0; j < keyword.length(); j++) {
            if (expr[i + j] != keyword[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            pos = i;
            break;
        }
    }

    if (pos != -1) { 
        string depID = "";
        for (int i = pos + 11; i < expr.length(); i++) {
            depID += expr[i];
        }
        Node<Task>* current = scheduler->getTaskList().getHead();
        bool found = false;

        while (current != nullptr) {
            if (current->task.getTaskID() == depID) {
                int depPriority = current->task.getEffectivePriority(scheduler);
                string num = to_string(depPriority);
                string newExpr = "";
                for (int i = 0; i < pos; i++) newExpr += expr[i];
                newExpr += num;
                expr = newExpr;
                found = true;
                break;
            }
            current = current->next;
        }

        if (!found) {
            cout << "Dependency " << depID << " not found.\n";
            return 0;
        }
    }

    auto prec = [](char op) {
        if (op == '*') return 2;
        if (op == '+') return 1;
        return 0;
    };

    stack<char> opStack;
    vector<string> postfix;
    string token = "";

    for (int i = 0; i < expr.length(); i++) {
        char c = expr[i];

        if (c == ' ') {
            if (token != "") {
                postfix.push_back(token);
                token = "";
            }
        } 
        else if (c == '+' || c == '*') {
            if (token != "") {
                postfix.push_back(token);
                token = "";
            }
            while (!opStack.empty() && prec(opStack.top()) >= prec(c)) {
                postfix.push_back(string(1, opStack.top()));
                opStack.pop();
            }
            opStack.push(c);
        } 
        else {
            token += c;
        }
    }

    if (token != "") postfix.push_back(token);
    while (!opStack.empty()) {
        postfix.push_back(string(1, opStack.top()));
        opStack.pop();
    }

    stack<double> eval;
    for (int i = 0; i < postfix.size(); i++) {
        string t = postfix[i];
        if (t == "+" || t == "*") {
            double b = eval.top(); eval.pop();
            double a = eval.top(); eval.pop();
            if (t == "+") eval.push(a + b);
            else eval.push(a * b);
        } else {
            eval.push(stod(t));
        }
    }

    return (int)eval.top();
}
