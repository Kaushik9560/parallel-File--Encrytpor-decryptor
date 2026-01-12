#include "ProcessManagement.hpp"
#include<iostream>
#include<cstring>
#include<sys/wait.h>
#include "Cryption.hpp"

ProcessManagement::ProcessManagement(){}
bool ProcessManagement::submitToQueue(std::unique_ptr<Task>task){
    taskQueue.push(std::move(task));
    return true;
}
void ProcessManagement::executeTasks(){
    while(!taskQueue.empty()){
        std::unique_ptr<Task> taskToExecute=std::move(taskQueue.front()); //task ki ownership leli ab jo variable uski phle ownership hold krra tha queue me vo faltu hai use pop krenge
        taskQueue.pop();
        std::cout<<"Executing Task: "<<taskToExecute->toString()<<std::endl;
        executeCryption(taskToExecute->toString());
    }
}
