#include <fstream>
#include <iostream>
#include <string>

int main(){
    std::string currentLine;
    
    std::string waypoints = "roygbvroygbv";
    int index = 0;
    int moves = 0;

    std::ifstream input("input.txt");
    while(getline(input, currentLine)){
        for (int i = 0; i < currentLine.length(); i++)
        {
            ++moves;
            ++index;
            while(waypoints[index] != currentLine[i]){
                ++moves;
                ++index;
            }
            index = index % 6;
        }
        
    }
    std::cout << moves << std::endl;
}

// ideas. use a string with two iterations of the path. index is the main tracker here. 