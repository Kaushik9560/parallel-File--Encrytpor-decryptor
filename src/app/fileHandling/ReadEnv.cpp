#include<iostream>
#include<string>
#include<fstream>
#include "IO.hpp"
#include<sstream>

class ReadEnv{
    public:
        std::string getenv(){
            std::string env_path = ".env";
            IO io(env_path);  //file path leti hai aur fstream (file open krke dedeti hai basically yahi chaiye hota h)
            std:: fstream f_stream=io.getFileStream();
            std::stringstream buffer;
            buffer<<f_stream.rdbuf();  //filestream ka actual data readable daldo buffer me
            std:: string content=buffer.str();
            return content;
        }

};