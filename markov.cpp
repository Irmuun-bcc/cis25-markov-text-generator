#include "markov.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Function 1: Join multiple words into one string [cite: 189]
string joinWords(const string words[], int startIndex, int count)
{
    string result = "";
    for (int i = 0; i < count; i++) {
        result += words[startIndex + i];
        if (i < count - 1) result += " ";
    }
    return result;
}

int readWordsFromFile(string filename, string words[], int maxWords) 
{
    ifstream inputFile(filename);
    if (!inputFile.is_open()) return -1;
    int counter = 0;
    while (counter < maxWords && inputFile >> words[counter]) {
        counter++;
    }
    inputFile.close();
    return counter;
}

int buildMarkovChain(const string words[], int numWords, int order, 
                     string prefixes[], string suffixes[], int maxChainSize) 
{
    int count = 0;

    for (int i = 0; i <= numWords - order - 1; i++) {
        if (count >= maxChainSize) break;
        prefixes[count] = joinWords(words, i, order);
        suffixes[count] = words[i + order];
        count++;
    }
    return count;
}

// Function 4: Find a random suffix for a given prefix [cite: 270]
string getRandomSuffix(const string prefixes[], const string suffixes[], 
                            int chainSize, string currentPrefix) 
{
    int matchCount = 0;
    for (int i = 0; i < chainSize; i++) {
        if (prefixes[i] == currentPrefix) matchCount++;
    }
    if (matchCount == 0) return "";

    int pick = rand() % matchCount;
    int currentMatch = 0;
    for (int i = 0; i < chainSize; i++) {
        if (prefixes[i] == currentPrefix) {
            if (currentMatch == pick) return suffixes[i];
            currentMatch++;
        }
    }
    return "";
}

// Function 5: Pick a random starting prefix [cite: 302]
string getRandomPrefix(const string prefixes[], int chainSize) {
    return prefixes[rand() % chainSize];
}

// Function 6: The main generation loop [cite: 314]
string generateText(const string prefixes[], const string suffixes[], 
                         int chainSize, int order, int numWords) {
    string currentPrefix = getRandomPrefix(prefixes, chainSize);
    string result = currentPrefix;
    
    // Split currentPrefix into an array to manage the "sliding window" [cite: 329]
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

    // Generate remaining words [cite: 341]
    for (int i = 0; i < numWords - order; i++) {
        string newWord = getRandomSuffix(prefixes, suffixes, chainSize, currentPrefix);
        if (newWord == "") break;
        
        result += " " + newWord;
        
        // Slide the window: discard oldest word, add newest [cite: 345]
        for (int j = 0; j < order - 1; j++) {
            currentWords[j] = currentWords[j + 1];
        }
        currentWords[order - 1] = newWord;
        currentPrefix = joinWords(currentWords, 0, order);
    }
    return result;
}