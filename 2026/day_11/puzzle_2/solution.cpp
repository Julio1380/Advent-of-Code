#include <fstream>
#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <algorithm>

/* 
Rework for reverse solve. 
Rework for range based solve. 
    - each instruction should completely change the available ranges. Merge ranges after every step to reduce storage.
    - ranges are inclusive. 
Determine reverse solve rules.

instruction map:
    if no condition, maps n -> n values
    
    newacc = oldacc + imm -> map ranges to ranges - imm.
    newacc = imm - oldacc -> map ranges to imm - ranges
    
    if condition, just check that for nop, the new value doesnt fulfill the condition and that for the operation, the oldacc value does fulfill the coniditon. 
*/

std::vector<std::pair<long long,long long>> ranges;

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

void interpret(std::string& line){
    // parse code. Update ranges with temp_range

    std::vector<std::pair<long long,long long>> newRanges;

    int index = 6;
    long long imm;
    bool conditional = false;
    long long compare;

    if (line[index] != 'a'){
        imm = readNumber(index, line);
    }else index += 3;
    index++;
    
    bool op = line[index] == '+'; // true = plus, false = minus
    index += 2;

    if (line[index] != 'a'){ // ok since guaranteed one imm. 
        imm = readNumber(index, line);
    }else index += 3;

    bool lt;

    if(line.find('>') != -1 || line.find('<') != -1){ 
        conditional = true;
        index = line.find_first_of('i') + 7; // jump to comparison symbol.
        if (line[index] == '<'){
            lt = true;
        }else
        {
            lt = false;
        }
        index += 2;
        compare = readNumber(index,line);
    }

    std::pair<long long,long long> oldRange, newRange;
    for (int i = 0; i < ranges.size(); i++)
    {
        oldRange = ranges[i];

        long long newFirst, newSecond;
        
        if(op){
            newFirst = oldRange.first - imm;
            newSecond = oldRange.second - imm;
        }else{
            newFirst = imm - oldRange.second;
            newSecond = imm - oldRange.first;
        }

        if(!conditional){
            newRanges.push_back(std::pair<long long,long long>(newFirst, newSecond));
        }else{
            if(lt){
                if(oldRange.first >= compare){ 
                    newRanges.push_back(oldRange);
                } else if( oldRange.second >= compare){ 
                    newRanges.push_back(std::pair<long long,long long>(compare, oldRange.second));
                } // 

                if(newSecond < compare){ // whole range fits the condition
                    newRanges.push_back(std::pair<long long,long long>(newFirst, newSecond));
                } else if( newFirst < compare){ // partial range fits condition
                    newRanges.push_back(std::pair<long long,long long>(newFirst, compare-1));
                }// default: whole range deoesn't fit the condition -> dont add the range.
            } else{
                if(oldRange.second <= compare){ 
                    newRanges.push_back(oldRange);
                } else if( oldRange.first <= compare){ 
                    newRanges.push_back(std::pair<long long,long long>(oldRange.first, compare));
                }// 

                if(newFirst > compare){ // whole range fits the condition
                    newRanges.push_back(std::pair<long long,long long>(newFirst, newSecond));
                } else if( newSecond > compare){ // partial range fits condition
                    newRanges.push_back(std::pair<long long,long long>(compare + 1, newSecond));
                }// default: whole range deoesn't fit the condition -> dont add the range.
            }
        }


    }
    
    ranges = newRanges;

}

void cleanRanges(){
    // merges ranges to minimum representation. 
    // normalize ranges
    // ordering
    std::sort(ranges.begin(), ranges.end());
    std::vector<std::pair<long long,long long>> newRanges;

    for (int i = 0; i < ranges.size(); i++)
    {
        if(i == ranges.size() - 1){ // last range in set, edge case to jump out. 
            newRanges.push_back(ranges[i]);
            continue;
        }
        if(ranges[i].first == ranges[i+1].first){ // if both starts with the same first, then the second is at least superset of first so the first range is irrelevant.
            continue; 
        }
        // Here, [i].first < [i+1].first
        if(ranges[i].second > ranges[i+1].first){ // overlap
            if(ranges[i].second < ranges[i+1].second){ // partial overlap, merge. 
                newRanges.push_back(std::pair<long long,long long>(ranges[i].first, ranges[i+1].second));
                i++;
                continue; 
            } else if(ranges[i].second >= ranges[i+1].second){ // first is a superset of second
                newRanges.push_back(ranges[i]);
                i++;            
                continue;
            }
        } else if(ranges[i].second == ranges[i+1].first || ranges[i].second == ranges[i+1].first - 1){ // adjacent with 0 or 1 overlap, merge. 
            newRanges.push_back(std::pair<long long,long long>(ranges[i].first, ranges[i+1].second));
            i++;
            continue;
        }

        //No merging condition found, just add the current range to the new set. (ranges[i].second < ranges[i+1].first)
        newRanges.push_back(ranges[i]);
    }
    
    ranges = newRanges;

}

int main(int argc, char* argv[]){
    std::string currentLine;
    long long acc = 2026;
    
    std::ifstream input(argv[1]);

    std::stack<std::string> code;
    while(getline(input, currentLine)){
        code.push(currentLine);
    }

    ranges.push_back(std::pair<long long,long long>(acc,acc));
    int size = code.size();

    for (int i = 0; i < size; i++)
    {
        interpret(code.top());
        std::cout << code.top() << std::endl;
        code.pop();

        
        cleanRanges();
    }
    
    long long count = 0;
    for (int  i = 0; i < ranges.size(); i++)
    {
        count += ranges[i].second - ranges[i].first + 1;
    }
    std::cout << count << std::endl;
    
}