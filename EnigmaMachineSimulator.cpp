#include <iostream>

using namespace std;

const char Alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
const char rotors[][27] = 
{ 
    "EKMFLGDQVZNTOWYHXUSPAIBRCJ", // First
    "AJDKSIRUXBLHWTMCQGZNPYFVOE", // Second
    "BDFHJLCPRTXVZNYEIWGAKMUSQO", // Third
    "ESOVPZJAYQUIRHXLNFTGKDCMWB", // Fourth
    "VZBRGITYUPSDNHLXAWMJQOFECK"  // Fifth
};

const char reflectors[][27] =
{
    "YRUHQSLDPXNGOKMIEBFZCWVJAT", // B
    "FVPJIAOYEDRZXWGCTKUQSBNMHL"  // C
};

// Letter Upon Each Rotor turns 
const char Notch[] = { 'Q', 'E', 'V', 'J', 'Z' };

const int MAX_INPUT = 1024;

int main()
{
    char chosenReflector = 0;
    int chosenRotors[3] = { 1, 2, 3 };
    char starRotorPositions[3] = { 'A', 'A', 'A' };

    char input[MAX_INPUT] = { 0 };

    
    cout << "Позиции на роторите преди обработката: " 
        << starRotorPositions[0] << " " << starRotorPositions[1] << " " << starRotorPositions[2] << "\n";

    cout << "Текст: ";
    cin >> input;

    return 0;
}

void processInput(char input[], int inputSize, char currentRotorPositions[], int chosenRotors[], int chosenReflector)
{
    char rotorTransformedText[MAX_INPUT] = { 0 };

    for (int i = 0; i < inputSize; i++)
    {
        char currentLetter = input[i];
        currentLetter = rotorProcessing(currentRotorPositions, i, chosenRotors, chosenReflector, currentLetter);
    }
}

char rotorProcessing(char currentRotorPositions[], int currentIndex, int chosenRotors[], int chosenReflector, char currentLetter)
{
    currentRotorPositions[2]++;

    moveRotor(currentRotorPositions, 2, chosenRotors);
    moveRotor(currentRotorPositions, 1, chosenRotors);
    moveRotor(currentRotorPositions, 0, chosenRotors);

    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, 2);
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, 1);
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, 0);
    currentLetter = reflectors[chosenReflector][findPositionInAlphabet(currentLetter)];
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, 0);
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, 1);
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, 2);

    return currentLetter;
}

void moveRotor(char currentRotorPositions[], int chosenRotorIndex, int chosenRotors[])
{
    if (currentRotorPositions[chosenRotorIndex] == Notch[(chosenRotors[chosenRotorIndex] - 1)] && chosenRotorIndex > 0)
    {
        currentRotorPositions[chosenRotorIndex - 1]++;
    }
    else if (currentRotorPositions[chosenRotorIndex] == 'Z' + 1)
    {
        currentRotorPositions[chosenRotorIndex] = 'A';
    }
}

char mapLetterToRotor(int chosenRotors[], char currentLetter, int rotorIndex)
{
    return rotors[chosenRotors[rotorIndex] - 1][findPositionInAlphabet(currentLetter)];
}

int findPositionInAlphabet(char letter)
{
    int index = 0;

    for (int i = 0; i < 27; i++)
    {
        if (Alphabet[i] == letter)
        {
            return index;
        }

        index++;
    }
}