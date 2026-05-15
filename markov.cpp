#include "markov.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;


string joinWords(const string words[], int startIndex, int count){
    string result = "";

    for (int i = 0; i < count; i++){
        result += words[startIndex + i];
        if (i < count - 1){
            result += " ";
        }
    }
    return result;
}

int readWordsFromFile(string filename, string words[], int maxWords) {
    ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        return -1;
    }
    int counter = 0;
    while (counter < maxWords && inputFile >> words[counter]) {
        counter++;
    }
    inputFile.close();
    return counter;
}

int buildMarkovChain(const string words[], int numWords, int order, 
                     string prefixes[], string suffixes[], int maxChainSize) {
    int count = 0;

    for (int i = 0; i <= numWords - order - 1; i++) {
        if (count >= maxChainSize){ 
            break;
        }
        prefixes[count] = joinWords(words, i, order);
        suffixes[count] = words[i + order];
        count++;
    }
    return count;
}


string getRandomSuffix(const string prefixes[], const string suffixes[], 
                            int chainSize, string currentPrefix){
    int matchCount = 0;
    for (int i = 0; i < chainSize; i++) {
        if (prefixes[i] == currentPrefix){
            matchCount++;
        }
    }
    if (matchCount == 0){
        return "";
    }

    int pick = rand() % matchCount;
    int currentMatch = 0;
    for (int i = 0; i < chainSize; i++) {
        if (prefixes[i] == currentPrefix) {
            if (currentMatch == pick) {
                return suffixes[i];
            }
            currentMatch++;
        }
    }
    return "";
}


string getRandomPrefix(const string prefixes[], int chainSize) {
    return prefixes[rand() % chainSize];
}


string generateText(const string prefixes[], const string suffixes[], 
                         int chainSize, int order, int numWords) {
    string currentPrefix = getRandomPrefix(prefixes, chainSize);
    string result = currentPrefix;

    string currentWords[10]; 
    int wordIndex = 0;
    string temp = "";
    
    for (int i = 0; i < currentPrefix.length(); i++) {
        if (currentPrefix[i] == ' ') {
            currentWords[wordIndex++] = temp;
            temp = "";
        } else {
            temp += currentPrefix[i];
        }
    }
    currentWords[wordIndex] = temp;

    for (int i = 0; i < numWords - order; i++) {
        string newWord = getRandomSuffix(prefixes, suffixes, chainSize, currentPrefix);
        if (newWord == ""){
            break;
        }
        result += " " + newWord;

        for (int j = 0; j < order - 1; j++) {
            currentWords[j] = currentWords[j + 1];
        }
        currentWords[order - 1] = newWord;
        currentPrefix = joinWords(currentWords, 0, order);
    }
    return result;
}