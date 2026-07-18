#include <iostream>
#include <string>
#include <vector>

using namespace std;

const string YES = "yes";
const string NO = "no";
const char LETTER_z = 'z';
const char LETTER_Z = 'Z';
const char LETTER_a = 'a';
const char LETTER_A = 'A';
const int DIFFERENT_ASCII_LETTERS = 32;

bool isAlphabet(char c);
char toLowerCase(char c);
bool checkSentence(int startIndex, int endIndex, string sentence);
void printResultOfSentences(vector<string>& sentences);

int main() {
    int numberOfSentences;
    cin >> numberOfSentences;
    cin.ignore();
    vector<string> sentences(numberOfSentences);
    for (int index=0; index<numberOfSentences; index++) {
        string sentence;
        getline(cin, sentence);
        sentences[index] = sentence;
    }
    printResultOfSentences(sentences);
}

bool isAlphabet(char c) {
    if (((c <= LETTER_z) && (c >= LETTER_a)) || ((c <= LETTER_Z) && (c >= LETTER_A))) {
        return true;
    }
    return false;
}

char toLowerCase(char c) {
    if (c <= LETTER_z && c >= LETTER_a) {
        return c;
    }
    else if(c <= LETTER_Z && c >= LETTER_A) {
        return (c + DIFFERENT_ASCII_LETTERS);
    }
    return c;
}

bool checkSentence(int startIndex, int endIndex, string sentence) {
    if (startIndex >= endIndex) {
        return true;
    }
    if (!isAlphabet(sentence[startIndex])) {
        return checkSentence(startIndex + 1, endIndex, sentence);
    }
    if (!isAlphabet(sentence[endIndex])) {
        return checkSentence(startIndex, endIndex - 1, sentence);
    }
    if (toLowerCase(sentence[startIndex]) != toLowerCase(sentence[endIndex])) {
        return false;
    }
    return checkSentence(startIndex + 1, endIndex - 1, sentence);
}

void printResultOfSentences(vector<string>& sentences) {
    for (int index=0; index<sentences.size(); index++) {
        if (checkSentence(0, sentences[index].length() - 1,sentences[index])) {
            cout << YES << endl;
        }
        else {
            cout << NO << endl;
        }
    }
}