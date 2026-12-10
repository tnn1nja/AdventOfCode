#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <functional>
#include <vector>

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

int main(){
    //Read File
    std::string line;
    std::ifstream file("test.txt");
    if(file.is_open()){
        std::getline(file, line);
        file.close();
    }else{
        std::cout << "Cannot open file." << std::endl;
        return -1;
    }

    //Process File
    std::vector<std::function<int()>> buttons;
    std::string button;
    std::stringstream lineStream(line);
    while(std::getline(lineStream, button, ' ')){
        if (button.at(1) == '*'){
            std::stoi(button.at(2))
        }
    }

    return 0;
}

//[](int value){multiplyButton()}