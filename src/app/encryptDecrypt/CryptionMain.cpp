#include<iostream>
// <> me system khud ke include wale path me find krta hai jo compiler ka predefined path hota hai 
//  "x.h" me compiler current file Directory se search krna shuru krta h header file
#include "Cryption.hpp"

int main(int argc,char* argv[]){
    if(argc!=2){
        std::cerr<<"Usage: ./cryption <task_data>"<<std::endl;
        return 1;
    }
    executeCryption(argv[1]);
    return 0;
}