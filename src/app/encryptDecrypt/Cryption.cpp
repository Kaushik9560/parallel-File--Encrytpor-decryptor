#include "Cryption.hpp"
#include "../processes/Task.hpp"   // iske paas jo text ara h use wapas deserealize krna h
#include "../fileHandling/ReadEnv.cpp"  // key leli

int executeCryption(const std::string &taskData){
    Task task = Task::fromString(taskData);  // deserialization

    ReadEnv env;
    std::string envKey = env.getenv();
    int key = std::stoi(envKey);

    char ch;

    if(task.action == Action::ENCRYPT){
        while(task.f_stream.get(ch)){
            ch = (static_cast<unsigned char>(ch) + key) % 256;

            task.f_stream.seekp(-1, std::ios::cur);
            task.f_stream.put(ch);

            task.f_stream.seekg(task.f_stream.tellp()); // 🔧 VERY IMPORTANT
        }
        task.f_stream.close();
    }else{
        while(task.f_stream.get(ch)){
            ch = (static_cast<unsigned char>(ch) - key + 256) % 256;

            task.f_stream.seekp(-1, std::ios::cur);
            task.f_stream.put(ch);

            task.f_stream.seekg(task.f_stream.tellp()); // 🔧 VERY IMPORTANT
        }
        task.f_stream.close();
    }

    return 0;
}

// std::ios::beg  file ke start se
// std::ios::cur  current position se
// std::ios::end  file ke end se
