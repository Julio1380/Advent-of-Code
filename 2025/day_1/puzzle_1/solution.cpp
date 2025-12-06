#include <iostream>
#include <string>
#include <fstream>

int calcLine(std::string);
int extractNumber(std::string, int);
int ctoi(char);

int main(){
    std::string line;
    int sum = 50;    
    std::ifstream inputLine("input.txt");
    int ans = 0;

    while(getline(inputLine, line)){
        sum += calcLine(line);
        sum = sum % 100;
        if (sum == 0){
            ans++;
        }
    }

    std::cout << ans << std::endl;
}

int calcLine(std::string line){
    
    int val = extractNumber(line, 1);
    if (line[0] == 'L')
    {
        val = -val;
    }

    return val;
}

int extractNumber(std::string line, int index){
    int multiplier = 10;
    int value = 0;

    while(index < line.length() && line[index] != ' '){
        value *= multiplier;
        value += ctoi(line[index]);
        index++;
    }

    return value;
}

int ctoi(char letter){
    return letter - '0';
}                
