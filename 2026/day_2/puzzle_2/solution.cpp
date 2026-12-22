#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

int main(int argc, char* argv[]){
    std::string currentLine;
    
    std::string waypoints = "rvbgyo";
    std::unordered_map<char, int> insts;

    std::ifstream input(argv[1]);
    while(getline(input, currentLine)){
        for (int i = 0; i < currentLine.length(); ++i)
        {
            insts[currentLine[i]] += 1;
        }
    }    
    
    int waypointGap = 5; // maximum gap size
    int maxSteps = insts['r'] * 6; // initial r steps

    for (int i = 1; i < waypoints.length(); ++i)
    {
        if (insts[waypoints[i]] != 0){
            maxSteps += waypointGap;
            maxSteps += (insts[waypoints[i]] -1) * 6;
            waypointGap = 5;
        }else{
            --waypointGap;
        }
    }
    
    std::cout << maxSteps << std::endl;

}