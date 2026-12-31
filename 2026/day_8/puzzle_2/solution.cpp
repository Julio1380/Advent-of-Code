#include <fstream>
#include <iostream>
#include <string>

long long passStart = 1679 + 100000000000000;
// long long passStart = 1679;
long long length = 16;
std::string seed = "snfmqphd";


long long calcSteps(long long index){
    long long steps = 1;
    
    long long compLength;
    while(true){
        compLength = steps * (steps + 1) /2; // N = 1 -> 1 , N=2 -> 3, N = 3 -> 6
        if (compLength > index - 8){ // 9 -> 1, 10 -> 2, 11 -> 3, thus steps is determining the step in which the value is generated. 
            return steps; 
        } 
        steps++;
    }
}

long long prevIndex(long long index){
    long long steps = calcSteps(index);
    long long sum = steps * (steps + 1) /2;
    long long upperBound = sum + 7; // + 7 to get offset with zero index.
    return steps + (upperBound - index) - 1; // base + reversal offset. sub 1 for 0 index
}

char findSource(long long index){
    std::cout << "current index: " << index << std::endl;
    char source;
    if (index >= 0 && index < seed.length()){
        source = seed[index];
    }
    else{
        long long newIndex = prevIndex(index);
        source = findSource(newIndex);
    }

    return source;
}

std::string generatePass(){
    std::string password = "";

    for(int i = 0; i < length; i++){
        std::cout << "finding letter: " << i << std::endl;
        password.push_back(findSource(passStart+i -1));
    }    
    return password;

}


int main(int argc, char* argv[]){

    std::cout << calcSteps(passStart) << std::endl;   
    std::string word = generatePass(); 
    std::cout << word << std::endl;
}
/*
NOTES:
for each letter, first find the Step that it is calculated in. -> should sub 8 from the position to get the position in the recursion. 
then find the value it was generated from by calculating the relative position of the letter within the step and adding to the 
values added in the step to get absolute position in the password. 

Repeat until 0 to 7. 

*/