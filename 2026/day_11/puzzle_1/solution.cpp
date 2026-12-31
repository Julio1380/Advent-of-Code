#include <fstream>
#include <iostream>
#include <string>

/* 
Markers: 
first arg starts at index 6. 
*/

long long readNumber(int& index, std::string& line){
    // must be safe for encountering EOL
    long long value = 0;
    bool negative = false;
    
    if (line[index] == '-'){
        negative = true;
        index++;
    }
    while(index < line.length() && line[index] != ' '){
        value *= 10;
        value += line[index]-'0';
        index++;
    }

    if (negative) value = -value;

    return value;
}

void interpret(long long& acc, std::string& line){
    // parse code.

    int index = 6;
    long long imm;
    long long compare;
    bool accFirst;

    if (line[index] != 'a'){
        imm = readNumber(index, line);
        accFirst = false;
    }else index += 3;
    index++;
    bool op = line[index] == '+'; // true = plus, false = minus
    index += 2;

    if (line[index] != 'a'){ // ok since guaranteed one imm. 
        imm = readNumber(index, line);
        accFirst = true;
    }else index += 3;

    bool lt;

    if(index < line.length()){
        index = line.find_first_of('i') + 7; // jump to comparison symbol.
        if (line[index] == '<'){
            lt = true;
        }else
        {
            lt = false;
        }
        index += 2;
        compare = readNumber(index,line);
        if(lt && !(acc < compare)) return;
        if(!lt && !(acc > compare)) return;
    }

    // safe to execute operation.
    
    if (accFirst){
        if(op){
            acc += imm;
        }
        else{
            acc -= imm;
        }
    }else{
        if(op){
            acc = imm + acc;
        }
        else{
            acc = imm - acc;
        }
    }


}

int main(int argc, char* argv[]){
    std::string currentLine;
    long long acc = 2026;
    
    std::ifstream input(argv[1]);
    while(getline(input, currentLine)){
        interpret(acc, currentLine);
    }

    std::cout << acc << std::endl;
}