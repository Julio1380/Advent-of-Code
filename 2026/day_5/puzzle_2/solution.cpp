#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>


int nine(int val){
    if (val == 0){
        return 9;
    }
    else {
        return std::stoi(std::to_string(val) + '9');
    }
}

bool test_nine(){
    if (nine(0) != 9) return false;
    if (nine(2) != 29) return false;
    if (nine(3) != 39) return false;
    return true;    
}

int eight(int val){
    if (val == 0){
        return 8;
    }
    else {
        return std::stoi(std::to_string(val) + '8');
    }
}

bool test_eight(){
    if (eight(0) != 8) return false;
    if (eight(2) != 28) return false;
    if (eight(3) != 38) return false;
    return true;    
}

int zeroToTwo(int val){
    std::string literal = std::to_string(val);

    for (int i = 0; i < literal.length(); i++)
    {
        if (literal[i] == '0') literal[i] = '2';
    }

    return std::stoi(literal);
}

bool test_zeroToTwo(){
    if (zeroToTwo(0) != 2) return false;
    if (zeroToTwo(33) != 33) return false;
    if (zeroToTwo(3005) != 3225) return false;
    return true;    
}

int divTwo(int val){

    return (int)(val/2);
}

bool test_divTwo(){
    if (divTwo(0) != 0) return false;
    if (divTwo(33) != 16) return false;
    if (divTwo(3004) != 1502) return false;
    return true;    
}

int oneToNine(int val){

    std::string literal = std::to_string(val);

    for (int i = 0; i < literal.length(); i++)
    {
        if (literal[i] == '1') literal[i] = '9';
    }

    return std::stoi(literal);
}

bool test_oneToNine(){
    if (oneToNine(0) != 0) return false;
    if (oneToNine(31) != 39) return false;
    if (oneToNine(3114) != 3994) return false;
    return true;    
}

int mulFive(int val){
    return val * 5;
}

bool test_mulFive(){
    if (mulFive(0) != 0) return false;
    if (mulFive(31) != 155) return false;
    if (mulFive(3114) != 15570) return false;
    return true;    
}

int mulSeven(int val){
    return val * 7;
}

bool test_mulSeven(){
    if (mulSeven(0) != 0) return false;
    if (mulSeven(31) != 217) return false;
    if (mulSeven(3114) != 21798) return false;
    return true;    
}

int bksp(int val){
    std::string result = std::to_string(val);
    result.pop_back();
    if(result == ""){
        return 0;
    }
    return std::stoi(result);
}

bool test_bksp(){
    if (bksp(0) != 0) return false;
    if (bksp(1) != 0) return false;
    if (bksp(3114) != 311) return false;
    return true;    
}

int octal(int val){
    if (val == 0) return 0;
    std::string temp = "";
    while(val != 0){
        temp.push_back((val%8) + '0');
        val = val/8;
    }
    
    std::string result = "";
    for (int i = temp.length()-1; i >= 0; i--)
    {
        result.push_back(temp[i]);
    }
    return std::stoi(result);
    
}

bool test_octal(){
    if (octal(0) != 0) return false;
    if (octal(31) != 37) return false;
    if (octal(3114) != 6052) return false;
    return true;    
}

void tests(){
    if(!test_nine){
        std::cout << "Func Nine failed." << std::endl;
        return;
    }
    if(!test_eight){
        std::cout << "Func Eight failed." << std::endl;
        return;
    }
    if(!test_zeroToTwo){
        std::cout << "Func zeroToTwo failed." << std::endl;
        return;
    }
    if(!test_divTwo){
        std::cout << "Func divTwo failed." << std::endl;
        return;
    }
    if(!test_oneToNine){
        std::cout << "Func oneToNine failed." << std::endl;
        return;
    }
    if(!test_mulFive){
        std::cout << "Func mulFive failed." << std::endl;
        return;
    }
    if(!test_mulSeven){
        std::cout << "Func mulSeven failed." << std::endl;
        return;
    }
    if(!test_bksp){
        std::cout << "Func bksp failed." << std::endl;
        return;
    }
    if(!test_octal){
        std::cout << "Func octal failed." << std::endl;
        return;
    }

    std::cout << "All tests passed." << std::endl;
}


int calc_helper(int val, int op){
    switch (op)
    {
    case 0:
        /* code */
        return octal(val);
        break;
    case 1:
        return bksp(val);
        break;
    case 2:
        return zeroToTwo(val);
        break;
    case 3:
        return mulSeven(val);
        break;
    case 4:
        return nine(val);
        break;
    case 5:
        return divTwo(val);
        break;
    case 6:
        return eight(val);
        break;
    case 7:
        return oneToNine(val);
        break;
    case 8:
        return mulFive(val);
        break;   
    default:
        return val;
        break;
    }
}

void mergeVec(std::vector<int> &main, std::vector<int> &addon){
    for (int i = 0; i < addon.size(); i++)
    {
        main.push_back(addon[i]);
    }
    return;
}

int solver(){
    int answer = 0;
    std::unordered_map<int,int> foundNumbers;
    std::vector<int> workingSet;
    std::vector<int> newSet;
    int temp;

    int count = 0;
    int count_next = 1;

    workingSet.push_back(0);
    int tempVal;

    while(count_next != count){
        newSet = {}; // reset the new set
        count = count_next;// active checker

        // explore by applying every operator to every value. 
        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < workingSet.size(); j++)
            {
                tempVal = calc_helper(workingSet[j], i);
                if (tempVal > 9999) continue; // reject large numbers

                if(foundNumbers[tempVal] == 0){ 
                    foundNumbers[tempVal] = 1;
                    newSet.push_back(tempVal);
                    count_next++;
                    answer += tempVal;
                }
            }
            
        }
        
        workingSet = newSet;

    }
    

    return answer;
}


int main(int argc, char* argv[]){
    // tests();
    std::cout << std::to_string(solver()) << std::endl;
}


