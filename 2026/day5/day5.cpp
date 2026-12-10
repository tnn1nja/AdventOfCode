#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <functional>
#include <vector>
#include <set>
#include <numeric>

#define BUTTON std::function<int(int)>

int appendButton(int value, int modifier){
    return value*10 + modifier;
}

int multiplyButton(int value, int modifier){
    return value*modifier;
}

int divideButton(int value, int modifier){
    return value/modifier;
}

int replaceButton(int value, char find, char replace){
    std::string sValue = std::to_string(value);
    std::replace(sValue.begin(), sValue.end(), find, replace);
    return stoi(sValue);
}

int octalButton(int value){
    int output = 0;
    int multipler = 1;
    while(value != 0){
        output += (value%8)*multipler;
        value /= 8;
        multipler *= 10;
    }
    return output;
}

int backspaceButton(int value){
    return value/10;
}

auto getButtonsFromFile(std::string filename){
    //Read File
    std::string line;
    std::ifstream file(filename);
    if(!file.is_open()){
        throw std::invalid_argument("Cannot open file: " + filename);
    }
    std::getline(file, line);
    file.close();

    //Process File
    std::vector<BUTTON> buttons;
    std::string button;
    std::stringstream lineStream(line);
    while(std::getline(lineStream, button, ' ')){
        if (button.length() == 3){
            int modifier = button.at(1) - '0';
            buttons.push_back([modifier](int value){
                return appendButton(value, modifier);
            });
        }else if (button.at(1) == '*'){
            int modifier = button.at(2) - '0';
            buttons.push_back([modifier](int value){
                return multiplyButton(value, modifier);
            });
        }else if (button.at(1) == '/'){
            int modifier = button.at(2) - '0';
            buttons.push_back([modifier](int value){
                return divideButton(value, modifier);
            });
        }else if (button.at(3) == '>'){
            char find = button.at(1);
            char replace = button.at(4);
            buttons.push_back([find, replace](int value){
                return replaceButton(value, find, replace);
            });
        }else if (button.at(1) == 'o'){
            buttons.push_back([](int value){
                return octalButton(value);
            });
        }else if (button.at(1) == 'b'){
            buttons.push_back([](int value){
                return backspaceButton(value);
            });
        }
    }

    return buttons;
}

void testAllButtons(std::vector<BUTTON>& buttons,
                    std::set<int>& results, int value, int depth){
    depth--;
    for(BUTTON button: buttons){
        int newValue = button(value);
        if(depth < 0 && results.find(newValue) != results.end()){
            continue;
        }
        if(newValue > 9999){
            continue;
        }
        results.insert(newValue);
        if (depth != 0){ //!= allows infinite depth
            testAllButtons(buttons, results, newValue, depth);
        } 
    }
}

int main(){
    std::vector<BUTTON> buttons;
    try{
        buttons = getButtonsFromFile("input.txt");
    }catch(std::invalid_argument e){
        std::cout << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    std::set<int> results;
    testAllButtons(buttons, results, 0, 3);
    std::cout << "Part One: " << 
            std::accumulate(results.begin(), results.end(), 0) << std::endl;

    results.clear();
    testAllButtons(buttons, results, 0, -1);
    std::cout << "Part Two: " <<
            std::accumulate(results.begin(), results.end(), 0) << std::endl;

    return EXIT_SUCCESS;
}