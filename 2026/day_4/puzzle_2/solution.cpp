#include <fstream>
#include <iostream>
#include <string>


int calcBarcodeLength(std::string&);
bool checkBarcodeLength(std::string&, int);


int main(int argc, char* argv[]){
    std::string currentLine;
    
    std::ifstream input(argv[1]);
    
    int totalBarcodeLength = 0;
    std::string bigBarcode = "";
    while(getline(input, currentLine)){
        bigBarcode = bigBarcode + currentLine;
    }  
    std::cout << calcBarcodeLength(bigBarcode) << std::endl;
}

int calcBarcodeLength(std::string& barcode){
    int i;
    for (i = 1; i < barcode.length(); i++)
    {
        if(checkBarcodeLength(barcode, i)) return i;
    }
    
}

bool checkBarcodeLength(std::string& barcode, int length){
    std::string map = "";
    for (int i = 0; i < barcode.length(); i++)
    {
        map = map + "0";
    }
    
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

