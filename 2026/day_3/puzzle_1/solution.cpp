#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]){
    std::string currentLine;
    
    std::ifstream input(argv[1]);
    std::vector<std::string> trees;
    
    while(getline(input, currentLine)){
        trees.push_back(currentLine);
    }

    int count = 0;
    int sideLength;

    for (int i = 0; i < trees.size(); ++i)
    {
        for (int j = 0; j < trees[0].length(); j++)
        {
            if (trees[i][j] == '.'){
                continue;
            }
            for (int k = j+1; k < trees[0].length(); k++)
            {
                sideLength = k-j;

                if(i+sideLength >= trees.size()) break;
                if (trees[i][k] == '.') continue;

                if(trees[i + sideLength][j] == '#' && trees[i+sideLength][k] == '#') ++count;
                
            }
            
        }
        
    }
    std::cout << count << std::endl;
    

}