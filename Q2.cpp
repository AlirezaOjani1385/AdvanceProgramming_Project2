#include <iostream>
#include <string>

using namespace std;

const int ASCII_ZERO = 48;
const char LETTER_z = 'z';
const char LETTER_Z = 'Z';
const char LETTER_a = 'a';
const char LETTER_A = 'A';
const int ASCII_NINE = 57;

bool isAlphabet(char c);
bool isNumber(char c);
string repeatString(string subDeocded, int repeatCount);
string decode(string sentenceOfCode, int& index);

int main() {
    int index = 0;
    string code;
    string result;
    while (cin >> code) {
        result = decode(code, index);
        cout << result << endl;
        index = 0;
    }
}

bool isAlphabet(char c) {
    if (((c <= LETTER_z) && (c >= LETTER_a)) || ((c <= LETTER_Z) && (c >= LETTER_A))) {
        return true;
    }
    return false;
}

bool isNumber(char c) {
    if (c >= ASCII_ZERO && c <= ASCII_NINE) {
        return true;
    }
    return false;
}

string repeatString(string subDeocded, int repeatCount) {
    if (repeatCount == 0) {
        return "";
    }
    return subDeocded + repeatString(subDeocded, repeatCount - 1);
}

string decode(string sentenceOfCode, int& index) {
    string decodedSentence;
    int numberOfRepeated = 0;
    while (index < sentenceOfCode.length()) {
        char characterOfCode = sentenceOfCode[index];
        if (isNumber(characterOfCode)) {
            numberOfRepeated = (numberOfRepeated * 10) + ((int)characterOfCode - ASCII_ZERO);
            index++;
        }
        else if(characterOfCode == '[') {
            index++;
            string subDecoded = decode(sentenceOfCode, index);
            decodedSentence += repeatString(subDecoded, numberOfRepeated);
            numberOfRepeated = 0;
        }
        else if (characterOfCode == ']') {
            index++;
            return decodedSentence;
        }
        else if(isAlphabet(characterOfCode)) {
            decodedSentence += characterOfCode;
            index++;
        }
    }
    return decodedSentence;
}