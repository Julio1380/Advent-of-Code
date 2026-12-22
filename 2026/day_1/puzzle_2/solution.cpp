#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

int parseInteger(std::string);

int main(){
    std::string currentLine;
    
    std::ifstream input("input.txt");
    int id;
    std::unordered_map<int, int> ids;

    while(getline(input, currentLine)){
        id = parseInteger(currentLine);
        ids[id] += 1;
    }

    int maxCount1 = INT_MAX, maxCount2 = INT_MAX, maxCount3 = INT_MAX;
    int maxVal1 = 0, maxVal2 = 0, maxVal3 = 0;

    for(auto i = ids.begin(); i != ids.end(); ++i){
        if(i->second <= maxCount1){
            maxVal3 = maxVal2;
            maxCount3 = maxCount2;
            maxVal2 = maxVal1;
            maxCount2 = maxCount1;
            maxVal1 = i->first;
            maxCount1 = i->second;
        } else if (i->second <= maxCount2){
            maxVal3 = maxVal2;
            maxCount3 = maxCount2;
            maxVal2 = i->first;
            maxCount2 = i->second;
        } else if(i->second <= maxCount3){
            maxVal3 = i->first;
            maxCount3 = i->second;
        }
    }

    std::cout << (maxVal1 * maxVal2 * maxVal3) << std::endl;
}


int parseInteger(std::string inputLine){
    int index = 0;
    while (inputLine[index] == ' ') index++;
    int value = 0;
    while(inputLine[index] >= '0' && inputLine[index] <= '9'){
        value *= 10;
        value += inputLine[index] - '0';
        index++;
    }
    return value;
}