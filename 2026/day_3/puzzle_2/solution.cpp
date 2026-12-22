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
            // handle the squares formed by trees that are on the same line, forming rectilinear squares. 
            for (int k = j+1; k < trees[0].length(); k++)
            {
                sideLength = k-j;

                if(i+sideLength >= trees.size()) break;
                if (trees[i][k] == '.') continue;

                if(trees[i + sideLength][j] == '#' && trees[i+sideLength][k] == '#') ++count;
                
            }
            // Handle non-standard squares.
            int horizDist, vertDist;

            for (int k = i+1; k < trees.size(); k++)
            {
                for (int l = j+1; l < trees[0].length(); l++)
                {
                    if (trees[k][l] == '#'){
                        vertDist = k-i;
                        horizDist = l-j;
                        
                        if (((k + horizDist) >= trees.size()) || ((j - vertDist) < 0) || ((l - vertDist) < 0) || ((i + horizDist) >= trees.size())) continue; // bounds checking
                        if (trees[i + horizDist][j - vertDist] == '#' && trees[k + horizDist][l - vertDist] == '#') ++count;
                    }
                    
                }
                
            }
            
            
        }
        
    }
    std::cout << count << std::endl;
    

}