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
const char Notch[] = { 'Q', 'E', 'V', 'J', 'Z', '\0' };

const int MAX_INPUT = 1024;

char rotorProcessing(char currentRotorPositions[], int currentIndex, int chosenRotors[], int chosenReflector, char currentLetter);
void moveRotor(char currentRotorPositions[], int chosenRotorIndex, int chosenRotors[]);
char mapLetterToRotor(int chosenRotors[], char currentLetter, int rotorIndex);
int findPositionInAlphabet(char letter);

int main()
{
    char chosenReflector = 0;
    int chosenRotors[3] = { 1, 2, 3 };
    char startRotorsLetterIndexes[4] = { 0, 0, 0, '\0' };
    char plugboardConnectionCables[][3] = 
    { 
        "AV",
        "BS",
        "CG",
        "DL",
        "FU",
        "HZ",
        "IN",
        "KM",
        "OW",
        "RX"
    };

    int plugboardCables = 10;

    char input[MAX_INPUT] = { 0 };

    
    cout << "Позиции на роторите преди обработката: " 
        << startRotorsLetterIndexes[0] << " " << startRotorsLetterIndexes[1] << " " << startRotorsLetterIndexes[2] << "\n";

    cout << "Текст: ";
    cin >> input;

    return 0;
}

void processInput(char input[], const int inputSize, char currentRotorsLetterIndexes[], int chosenRotors[], int chosenReflector, int plugboardCablesCount, 
    char plugboardConnectionCables[][2])
{
    char cypheredText[MAX_INPUT] = { 0 };

    for (int i = 0; i < inputSize; i++)
    {
        char currentLetter = input[i];

        currentLetter = mapLetterToPlugboardCable(currentLetter, plugboardConnectionCables, plugboardCablesCount);
        
        currentLetter = rotorProcessing(currentRotorsLetterIndexes, i, chosenRotors, chosenReflector, currentLetter);

        currentLetter = mapLetterToPlugboardCable(currentLetter, plugboardConnectionCables, plugboardCablesCount);
        
        cypheredText[i] = currentLetter;
    }
}

char mapLetterToPlugboardCable(char currentLetter, char plugboardConnectionCables[][2], int plugboardCablesCount)
{
    for (int i = 0; i < plugboardCablesCount; i++)
    {
        if (plugboardConnectionCables[i][0] == currentLetter)
        {
            currentLetter = plugboardConnectionCables[i][1];
            break;
        }
    }

    return currentLetter;
}

char rotorProcessing(char currentRotorsLetterIndexes[], int currentIndex, int chosenRotors[], int chosenReflector, char currentLetter)
{
    int rightRotorIndex = 2;
    int middleRotorIndex = 1;
    int leftRotorIndex = 0;

    currentRotorsLetterIndexes[rightRotorIndex]++;

    moveRotor(currentRotorsLetterIndexes, rightRotorIndex, chosenRotors);
    moveRotor(currentRotorsLetterIndexes, middleRotorIndex, chosenRotors);
    moveRotor(currentRotorsLetterIndexes, leftRotorIndex, chosenRotors);

    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, rightRotorIndex);
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, middleRotorIndex);
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, leftRotorIndex);
    currentLetter = reflectors[chosenReflector][findPositionInAlphabet(currentLetter)];
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, leftRotorIndex);
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, middleRotorIndex);
    currentLetter = mapLetterToRotor(chosenRotors, currentLetter, rightRotorIndex);

    return currentLetter;
}

void moveRotor(char currentRotorsLetterIndexes[], int rotorPositionIndex, int chosenRotors[])
{
    int currentRotorIndex = (chosenRotors[rotorPositionIndex] - 1);

    if (currentRotorsLetterIndexes[rotorPositionIndex] == Notch[currentRotorIndex] && currentRotorIndex > 0)
    {
        currentRotorsLetterIndexes[rotorPositionIndex - 1]++;
    }
    else if (currentRotorsLetterIndexes[rotorPositionIndex] == 'Z' + 1)
    {
        currentRotorsLetterIndexes[rotorPositionIndex] = 'A';
    }
}

char transformLetterWithRotor(int currentRotorPositions[], int chosenRotors[], char currentLetter, int rotorPosition)
{
    int chosenRotorIndex = chosenRotors[rotorPosition];    
    int currentLetterOnChosenRotor = currentRotorPositions[rotorPosition];
    return (rotors[chosenRotorIndex][currentLetterOnChosenRotor] + currentLetter) % 26;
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