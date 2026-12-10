#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <functional>
#include <vector>
#include <set>
#include <numeric>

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
    std::getline(file, line);
    file.close();

    //Process File
    std::vector<std::function<int(int)>> buttons;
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

void testAllButtons(std::vector<std::function<int(int)>>& buttons, std::set<int>& results, int value, int depth){
    depth--;
    for(std::function<int(int)> button: buttons){
        value = button(value);
        results.insert(value);
        if (depth > 0){
            testAllButtons(buttons, results, value, depth);
        }
    }
}

int main(){
    auto buttons = getButtonsFromFile("test.txt");

    std::set<int> results;
    int startValue = 0;
    testAllButtons(buttons, results, startValue, 3);
    std::cout << std::accumulate(results.begin(), results.end(), 0) << std::endl;

    return 0;
}