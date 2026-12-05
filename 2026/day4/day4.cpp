#include <iostream>
#include <string>
#include <fstream>

using namespace std;

char wildcard = '?';

bool matches(int x, int y){
    return x == wildcard || y == wildcard || x == y;
}

bool validPattern(string barcode, string pattern){
    for(int i = 0; i < barcode.length(); i++){
        int patternIndex = i%pattern.length();
        if(matches(barcode[i], pattern[patternIndex])){
            if(pattern[patternIndex] == wildcard){
                pattern[patternIndex] = barcode[i];
            }
        }else{
            return false;
        }
    }
    return true;
}

int getMinInstructions(string barcode){
    for(int i = 1; i < barcode.length(); i++){
        if(matches(barcode[i], barcode[0])){
            string pattern = barcode.substr(0, i);
            if(validPattern(barcode.substr(i), pattern)){
                return pattern.length();
            }
        }
    }
    return barcode.length();
}

int main(){
    int partOne = 0;
    int partTwo = 0;

    string partTwoBarcode;
    string line;
    ifstream file("input.txt");
    if (file.is_open()){
        while(getline(file, line)){
            partTwoBarcode += line;
            partOne += getMinInstructions(line);
        }
        file.close();
        partTwo = getMinInstructions(partTwoBarcode);

        cout << "Part One: " << partOne << endl;
        cout << "Part Two: " << partTwo << endl;
    }else{
        cout << "Cannot open file." << endl;
    }

    return 0;
}