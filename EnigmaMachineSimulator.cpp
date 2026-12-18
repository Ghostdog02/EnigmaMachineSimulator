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

char rotorProcessing(int currentRotorPositions[], int currentIndex, int chosenRotors[], int chosenReflector, char currentLetter);
void moveRotor(int currentRotorPositions[], int chosenRotorIndex, int chosenRotors[]);
char forwardRotorTransformation(int currentRotorPositions[], int chosenRotors[], char currentLetter, int rotorIndex);
char mapLetterToPlugboardCable(char currentLetter, char plugboardConnectionCables[][3], int plugboardCablesCount);
int findPositionInAlphabet(char letter);
void processInput(char input[], const int inputSize, int currentRotorPositions[], int chosenRotors[], int chosenReflector, 
    int plugboardCablesCount, 
    char plugboardConnectionCables[][3]);

int main()
{
    char chosenReflector = 0;
    int chosenRotors[3] = { 1, 2, 3 };
    int startRotorPositions[4] = { 0, 0, 0 };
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

    // char input[MAX_INPUT] = "Hello world";
    char input[MAX_INPUT] = "YWZZV MVLGLX";

    
    // cout << "Позиции на роторите преди обработката: " 
    //     << startRotorsLetterIndexes[0] << " " << startRotorsLetterIndexes[1] << " " << startRotorsLetterIndexes[2] << "\n";

    // cout << "Текст: ";
    // cin >> input;

    processInput(input, 12, startRotorPositions, chosenRotors, chosenReflector, plugboardCables, plugboardConnectionCables);

    for (int i = 0; i < 12; i++)
    {
        std::cout << input[i];
    }
    
    std::cout << "\n";

    return 0;
}

void processInput(char input[], const int inputSize, int currentRotorPositions[], int chosenRotors[], int chosenReflector, 
    int plugboardCablesCount, 
    char plugboardConnectionCables[][3])
{
    for (int i = 0; i < inputSize; i++)
    {
        char currentLetter = input[i];

        if (currentLetter >= 'a' && currentLetter <= 'z') {
            currentLetter = currentLetter - ('a' - 'A'); // Subtract 32
        }

        currentLetter = mapLetterToPlugboardCable(currentLetter, plugboardConnectionCables, plugboardCablesCount);
        
        currentLetter = rotorProcessing(currentRotorPositions, i, chosenRotors, chosenReflector, currentLetter);

        currentLetter = mapLetterToPlugboardCable(currentLetter, plugboardConnectionCables, plugboardCablesCount);
        
        input[i] = currentLetter;
    }
}

char mapLetterToPlugboardCable(char currentLetter, char plugboardConnectionCables[][3], int plugboardCablesCount)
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

char rotorProcessing(int currentRotorPositions[], int currentIndex, int chosenRotors[], int chosenReflector, 
    char currentLetter)
{
    int rightRotorIndex = 2;
    int middleRotorIndex = 1;
    int leftRotorIndex = 0;

    currentRotorPositions[rightRotorIndex]++;

    moveRotor(currentRotorPositions, rightRotorIndex, chosenRotors);
    moveRotor(currentRotorPositions, middleRotorIndex, chosenRotors);
    moveRotor(currentRotorPositions, leftRotorIndex, chosenRotors);

    if (currentLetter != ' ' && currentLetter != ',' && currentLetter != '.')
    {        
        currentLetter = forwardRotorTransformation(currentRotorPositions, chosenRotors, currentLetter, rightRotorIndex);
        currentLetter = forwardRotorTransformation(currentRotorPositions, chosenRotors, currentLetter, middleRotorIndex);
        currentLetter = forwardRotorTransformation(currentRotorPositions, chosenRotors, currentLetter, leftRotorIndex);
        currentLetter = reflectors[chosenReflector][findPositionInAlphabet(currentLetter)];
        currentLetter = forwardRotorTransformation(currentRotorPositions, chosenRotors, currentLetter, leftRotorIndex);
        currentLetter = forwardRotorTransformation(currentRotorPositions, chosenRotors, currentLetter, middleRotorIndex);
        currentLetter = forwardRotorTransformation(currentRotorPositions, chosenRotors, currentLetter, rightRotorIndex);
    }
    

    return currentLetter;
}

void moveRotor(int currentRotorPositions[], int rotorPositionIndex, int chosenRotors[])
{
    int currentRotorIndex = (chosenRotors[rotorPositionIndex] - 1);

    if (currentRotorPositions[rotorPositionIndex] == Notch[currentRotorIndex] && currentRotorIndex > 0)
    {
        currentRotorPositions[rotorPositionIndex - 1]++;
    }
    else if (currentRotorPositions[rotorPositionIndex] == 'Z' + 1)
    {
        currentRotorPositions[rotorPositionIndex] = 'A';
    }
}

char forwardRotorTransformation(int currentRotorPositions[], int chosenRotors[], char currentLetter, int rotorPositionIndex)
{
    int chosenRotorIndex = chosenRotors[rotorPositionIndex];    
    int currentLetterOnChosenRotor = currentRotorPositions[rotorPositionIndex];
    int offset = findPositionInAlphabet(currentRotorPositions[rotorPositionIndex]);

    int inIndex = (findPositionInAlphabet(currentLetter) + offset) % 26;
    char wired  = rotors[chosenRotorIndex][inIndex];          
    int position = (findPositionInAlphabet(wired) - offset + 26) % 26;

    return Alphabet[position];
}

char backwardRotorTransformation(int currentRotorPositions[], int chosenRotors[], char currentLetter, int rotorPositionIndex)
{
    int chosenRotorIndex = chosenRotors[rotorPositionIndex];    
    int currentLetterOnChosenRotor = currentRotorPositions[rotorPositionIndex];
    int offset = findPositionInAlphabet(currentRotorPositions[rotorPositionIndex]);

    int inIndex = (findPositionInAlphabet(currentLetter) + offset) % 26;
    int position = (Alphabet[(findPositionInAlphabet(currentLetter) + offset) % 26] - offset + 26) % 26;
    return Alphabet[position];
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

    return -1;
}