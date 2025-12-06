#include <iostream>
#include <ostream>
#include <string>
#include <fstream>
#include <sys/types.h>
#include "solution.h"


int solution(std::string fileName){
    std::string line;
    std::ifstream inputLine(fileName);
    int sum = 50;    
    int ans = 0;
    int temp;

    while(getline(inputLine, line)){
        // Get the rotation
        temp = calcLine(line);

        // Find # of full rotations, add directly to answer.
        int spin = temp/100;
        if (spin < 0){
            spin = -spin;
        }
        ans += spin;
        // Remove all full rotations from temp. Should now be -100 < temp < 100
        int modTemp = temp - 100 * (temp/100);
        // Similar problem to part 1 now.
        // Cases: temp = 0. Dont add. Only complete spins, so whole spins work for the answer.
        // temp != 0, sum = 0. add
        // temp != 0, sum < 0 or > 100. add
        // sum < 100 and sum > 0 dont add.
        int oldSum = sum;
        sum += modTemp;
        
        // Number has moved.
        if (modTemp != 0){
            // Number has passed "0".
            if (sum >= 100) {
                ans++;
            }
            if (sum <= 0 && oldSum != 0) {
                ans++;
            }
        }
        // Return sum value to the absolute position.
        sum = sum % 100;
        if (sum < 0) {
            sum += 100;
        }
    }

    return ans;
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
