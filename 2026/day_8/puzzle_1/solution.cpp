#include <fstream>
#include <iostream>
#include <string>

int passStart = 1679, length = 16;

std::string generatePass(std::string seed, int totLength){

    std::string word = seed;
    int n = 1;
    while (word.length() < totLength){
        for (int i = n+n-2; i > n-2; i--)
        {
            word.push_back(word[i]);
        }
        n++;        
    }
    return word;
}

int main(int argc, char* argv[]){
    std::string seed = "snfmqphd";

    std::string word = generatePass(seed, passStart + length);
    
    std::cout << word.substr(passStart-1, length) << std::endl;
}