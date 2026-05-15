#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "markov.h"
using namespace std;


int main() {
    srand(time(0)); 

    string filename = "input.txt"; 
    int order, numToGenerate;

    cout << "Using fixed file: " << filename << endl;
    
    cout << "Enter order (1, 2, or 3): ";
    cin >> order;

    cout << "Enter number of words to generate: ";
    cin >> numToGenerate;

    const int MAX_WORDS = 100000;
    static string words[MAX_WORDS];
    static string prefixes[MAX_WORDS];
    static string suffixes[MAX_WORDS];

    int numWords = readWordsFromFile(filename, words, MAX_WORDS); 
    
    if (numWords == -1) {
        cout << "Error: Could not find '" << filename << "'. Make sure it exists in this folder!" << endl;
        return 1;
    }

    int chainSize = buildMarkovChain(words, numWords, order, prefixes, suffixes, MAX_WORDS); 
    
    if (chainSize > 0) {
        string output = generateText(prefixes, suffixes, chainSize, order, numToGenerate); 
        cout << "Generated text:" << endl << output << endl;
    } else {
        cout << "Error: The file is empty or too short for this order." << endl;
    }

    return 0;
}