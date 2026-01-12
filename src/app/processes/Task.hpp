// Tast data type bnayenge
#ifndef TASK_HPP
// Agar aap ek .hpp / .h file ko program me baar-baar #include kar dete ho, to compiler errors aa sakte hain (redefinition errors).
// Header guard ye ensure karta hai ki file sirf ek hi baar include ho.
#define TASK_HPP
#include<string>
#include<iostream>
#include "../fileHandling/IO.hpp"
#include<sstream>
// enum class = ek type jisme limited choices hoti hain

// Type safe = galat value assign nahi kar sakte

// Code clear aur readable banata hai
enum class Action{
    ENCRYPT,
    DECRYPT
};
struct Task
{
    std::string filePath;
    std::fstream f_stream;
    Action action;
    // && use krte h temporary object ka reference pass krne k liye 
    Task(std::fstream &&stream,Action act,std::string filePath): f_stream(std::move(stream)),action(act),filePath(filePath){}
    // aise bhi kar sakte hai 
    // f_stream=std::move(stream);
    // action=act;
    // filePath=filePath
    std::string toString(){
        // Serialization (ostream) = object ko store/send karne layak banana
        std::ostringstream oss;
        oss<<filePath<<","<<(action==Action::ENCRYPT?"ENCRYPT":"DECRYPT");
        return oss.str();
    }
            // Deserialization (istream) = us stored data ko wapas object banana
        static Task fromString(const std::string &taskData){
            std::istringstream iss(taskData);
            std::string filePath;
            std::string actionStr;
            if(std::getline(iss,filePath,',') && std::getline(iss,actionStr)){
                Action action=(actionStr=="ENCRYPT"?Action::ENCRYPT:Action::DECRYPT);
                IO io(filePath);
                std::fstream f_stream = std::move(io.getFileStream());
                if(f_stream.is_open()){
                    // move() isliye use hota taki jo bhi filestream aari hai uska copy mt lao direct uski ownership dedo (faster)
                    return Task(std::move(f_stream),action,filePath);
                }else{
                    throw std::runtime_error("Failed to Open file "+ filePath);
                }
            }else{
                throw std::runtime_error("Invalid  Task data format");
            }
        }
};

#endif