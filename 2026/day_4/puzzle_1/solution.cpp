#include <fstream>
#include <iostream>
#include <string>

int calcBarcodeLength(std::string&);
bool checkBarcodeLength(std::string&, int);


int main(int argc, char* argv[]){
    std::string currentLine;
    
    std::ifstream input(argv[1]);
    
    int totalBarcodeLength = 0;
    
    while(getline(input, currentLine)){
        totalBarcodeLength += calcBarcodeLength(currentLine);
    }  
    std::cout << totalBarcodeLength << std::endl;
}

int calcBarcodeLength(std::string& barcode){
    int i;
    for (i = 1; i < 8; i++)
    {
        if(checkBarcodeLength(barcode, i)) return i;
    }
    
}

bool checkBarcodeLength(std::string& barcode, int length){
    char map[9] = "00000000";
    int index;
    for (int i = 0; i < barcode.length(); i++)
    {
        if(barcode[i] != '?'){
            index = i % length;
            if(map[index] != '0' && map[index] != barcode[i]){
                return false;
            }
            else
            {
                map[index] = barcode[i];
            }
        }
    }
    return true;
}

