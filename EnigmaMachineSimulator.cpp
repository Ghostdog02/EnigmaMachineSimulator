#include <iostream>
#include <fstream>

using namespace std;

const char Alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
//Aplhabet -> Rotor
const char rotors[][27] = 
{ 
    "EKMFLGDQVZNTOWYHXUSPAIBRCJ", // Rotor I
    "AJDKSIRUXBLHWTMCQGZNPYFVOE", // Rotor II
    "BDFHJLCPRTXVZNYEIWGAKMUSQO", // Rotor III
    "ESOVPZJAYQUIRHXLNFTGKDCMWB", // Rotor IV
    "VZBRGITYUPSDNHLXAWMJQOFECK"  // Rotor V
};

//Rotor -> Alphabet
const char inverseRotors[5][27] = {
    "UWYGADFPVZBECKMTHXSLRINQOJ", // Rotor I   inverse
    "AJPCZWRLFBDKOTYUQGENHXMIVS", // Rotor II  inverse
    "TAGBPCSDQEUFVNZHYIXJWLRKOM", // Rotor III inverse
    "HZWVARTNLGUPXQCEJMBSKDYOIF", // Rotor IV  inverse
    "QCYLXWENFTZOSMVJUDKGIARPHB"  // Rotor V   inverse
};

const char reflectors[][27] =
{
    "YRUHQSLDPXNGOKMIEBFZCWVJAT", // B
    "FVPJIAOYEDRZXWGCTKUQSBNMHL"  // C
};

// Letter Upon Each Rotor turns 
const char Notch[] = { 'Q', 'E', 'V', 'J', 'Z', '\0' };

const int MAX_INPUT = 1024;

int ringSettings[3] = { 1, 2, 3 };

void printMenu();
char rotorProcessing(int currentRotorPositions[], int chosenRotors[], int chosenReflector, char currentLetter);
void moveRotor(int currentRotorPositions[], int chosenRotorIndex, int chosenRotors[]);
char rotorTransformation(int currentRotorPositions[], int chosenRotors[], char currentLetter, int rotorPositionIndex, bool isLeftDirected);
char mapLetterToPlugboardCable(char currentLetter, char plugboardConnectionCables[][3], int plugboardCablesCount);
int findPositionInAlphabet(char letter);
void processInput(char input[], const int inputSize, int currentRotorPositions[], int chosenRotors[], int chosenReflector, 
    int plugboardCablesCount, 
    char plugboardConnectionCables[][3]);
char encrypt(char currentLetter, char plugboardConnectionCables[][3], int plugboardCablesCount, int currentRotorPositions[],
    int chosenRotors[], int chosenReflector);
void processInputFile(char plugboardConnectionCables[][3], int plugboardCablesCount, int currentRotorPositions[],
    int chosenRotors[], int chosenReflector);

int main()
{
    char chosenReflector = 0;

    // Left, middle, right
    int chosenRotors[3] = { 0, 1, 2 };
    int startRotorPositions[3] = { 0, 0, 0 };

    char plugboardConnectionCables[][3] = 
    { 
    };

    int plugboardCablesCount = 0;

    // char input[MAX_INPUT] = "Hello World";
    char input[MAX_INPUT] = "AXQCR DIMOB";
    int inputSize = 11;
    
    cout << "Позиции на роторите преди обработката: " 
    << startRotorPositions[0] << " " << startRotorPositions[1] << " " << startRotorPositions[2] << "\n";
    
    cout << "Текст: ";
    // char input[MAX_INPUT] = "YWZZV MVLGLX";
    // cin >> input;
    
    printMenu();

    int menuOption = 0; 

    cout << "> ";
    cin >> menuOption;

    switch (menuOption)
    {
        case NULL:
            cout << "Грешка: Въведете число от 1 до 4 включително";
            break;
        case 1:
        {
            cin >> input;
            if (input != NULL)
            {
                processInput(input, inputSize, startRotorPositions, chosenRotors, chosenReflector, plugboardCablesCount, 
                    plugboardConnectionCables);
            }
        }
        case 2:
        {
            processInputFile(plugboardConnectionCables, plugboardCablesCount, startRotorPositions, 
                chosenRotors, chosenReflector);

           
        }
        case 3:
            cout << "Грешка: Въведете число от 1 до 4 включително";
            break;
        case 4:
            cout << "Грешка: Въведете число от 1 до 4 включително";
            break;
        default:
            break;
    }

    processInput(input, inputSize, startRotorPositions, chosenRotors, chosenReflector, plugboardCablesCount, plugboardConnectionCables);

    return 0;
}

void readInputFile(char inputPath[], char outputPath[])
{
    
}

void printMenu()
{
    cout << "===== ENIGMA I =====" << "\n";
    cout << "1. Шифриране и дешифриране на текст" << "\n";
    cout << "2. Шифриране и дешифриране на файл" << "\n";
    cout << "3. Настройка на машината" << "\n";
    cout << "4. Изход" << "\n";
}

void printResult(char* result, char outputPath[], int size)
{
    std::ofstream out(outputPath);
    if (!out.is_open()) {
        std::cerr << "Cannot open output file\n";
        return;
    }
        
    for (size_t i = 0; i < size; i++) {
        out << *(result + i);
        if ((i + 1) % 5 == 0)
            out << ' ';
    }

    out.close();

    delete[] result;
}

void processInputFile(char plugboardConnectionCables[][3], int plugboardCablesCount, int currentRotorPositions[],
    int chosenRotors[], int chosenReflector)
{
    size_t maxCharacterCount = 50; 
    char inputPath[] = "";
    char outputPath[] = "";

    cout << "Входен файл:" << "\n";
    cin >> inputPath;
    cout << "Изходен файл:" << "\n";
    cin >> outputPath;

    std::ifstream in(inputPath);
    if (!in.is_open()) {
        std::cerr << "Cannot open input file\n";
        return;
    }
    
    char* result = new char[maxCharacterCount] { 0 };
    int processedCount = 0;
    char ch;

    while (in.get(ch)) 
    {
        if (processedCount == maxCharacterCount)
        {
            maxCharacterCount *= 2;
            char* newResult = new char[maxCharacterCount] { 0 };

            for (int i = 0; i < maxCharacterCount / 2; i++)
            {
                *(newResult + i) = *(result + i);
            }

            delete[] result;
            result = newResult;
        }
        
        // TO DO Remove method and create own!!!
        if (std::isalpha(ch)) 
        {
            char encrypted = encrypt(ch, plugboardConnectionCables, plugboardCablesCount, currentRotorPositions,
                chosenRotors, chosenReflector);
            *(result + processedCount) = encrypted;
            processedCount++;
        }
    }

    in.close();

    printResult(result, outputPath, processedCount);
}

void processInput(char input[], const int inputSize, int currentRotorPositions[], int chosenRotors[], int chosenReflector, 
    int plugboardCablesCount, 
    char plugboardConnectionCables[][3])
{
    std::cout << "Позиции на роторите преди обработката: " << Alphabet[currentRotorPositions[0]] << " " 
        << Alphabet[currentRotorPositions[1]] << " "
        << Alphabet[currentRotorPositions[2]] << "\n";

    for (int i = 0; i < inputSize; i++)
    {
        char currentLetter = input[i];
        
        input[i] = encrypt(currentLetter, plugboardConnectionCables, plugboardCablesCount, currentRotorPositions,
            chosenRotors, chosenReflector);
    }

    cout << "Резултат: ";
    for (int i = 0; i < inputSize; i++)
    {
        std::cout << input[i];
    }
    
    std::cout << "\n";

    std::cout << "Позиции на роторите след обработката: " << Alphabet[currentRotorPositions[0]] << " " 
        << Alphabet[currentRotorPositions[1]] << " "
        << Alphabet[currentRotorPositions[2]] << "\n";
}

char encrypt(char currentLetter, char plugboardConnectionCables[][3], int plugboardCablesCount, int currentRotorPositions[],
    int chosenRotors[], int chosenReflector)
{
    if (currentLetter >= 'a' && currentLetter <= 'z') {
            currentLetter = currentLetter - ('a' - 'A'); // Subtract 32
        }

    currentLetter = mapLetterToPlugboardCable(currentLetter, plugboardConnectionCables, plugboardCablesCount);
    
    currentLetter = rotorProcessing(currentRotorPositions, chosenRotors, chosenReflector, currentLetter);

    currentLetter = mapLetterToPlugboardCable(currentLetter, plugboardConnectionCables, plugboardCablesCount);

    return currentLetter;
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

char rotorProcessing(int currentRotorPositions[], int chosenRotors[], int chosenReflector, 
    char currentLetter)
{
    int rightRotorIndex = 2;
    int middleRotorIndex = 1;
    int leftRotorIndex = 0;

    currentRotorPositions[rightRotorIndex]++;

    moveRotor(currentRotorPositions, rightRotorIndex, chosenRotors);
    moveRotor(currentRotorPositions, middleRotorIndex, chosenRotors);
    moveRotor(currentRotorPositions, leftRotorIndex, chosenRotors);

    cout << "currentRotorPositions become: " << endl;

    for (size_t i = 0; i < 3; i++)
    {
        cout << currentRotorPositions[i] << " ";
    }
    
    cout << endl;

    if (currentLetter != ' ' && currentLetter != ',' && currentLetter != '.')
    {        
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, rightRotorIndex, true);
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, middleRotorIndex, true);
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, leftRotorIndex, true);

        cout << "\n";
        cout << "Input letter for Reflector" << " " << currentLetter << " ";
        currentLetter = reflectors[chosenReflector][findPositionInAlphabet(currentLetter)];
        cout << "\n";
        cout << "Output letter for Reflector" << " " << currentLetter;
        cout << "\n";

        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, leftRotorIndex, false);
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, middleRotorIndex, false);
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, rightRotorIndex, false);
    }    

    return currentLetter;
}

void moveRotor(int currentRotorPositions[], int rotorPositionIndex, int chosenRotors[])
{
    int currentRotorIndex = chosenRotors[rotorPositionIndex];

    if (rotors[currentRotorIndex][currentRotorPositions[rotorPositionIndex]] == Notch[currentRotorIndex] && currentRotorIndex > 0)
    {
        currentRotorPositions[rotorPositionIndex - 1]++;
    }
    // If it reaches Z + 1 then it resets to A
    else if (currentRotorPositions[rotorPositionIndex] == 27)
    {
        currentRotorPositions[rotorPositionIndex] = 0;
    }
}

char rotorTransformation(int currentRotorPositions[], int chosenRotors[], char currentLetter, int rotorPositionIndex, bool isLeftDirected)
{
    cout << "\n";
    cout << "Input letter for Rotor" << chosenRotors[rotorPositionIndex] << " " << currentLetter;
    cout << "\n";

    int chosenRotorIndex = chosenRotors[rotorPositionIndex];  
    int offset = (currentRotorPositions[rotorPositionIndex] - ringSettings[rotorPositionIndex] + 26) % 26;

    int shiftIn = (findPositionInAlphabet(currentLetter) + offset) % 26;
    char wired  = '\0';

    if (isLeftDirected)
    {
        wired = rotors[chosenRotorIndex][shiftIn];
    }
    else
    {
        wired = inverseRotors[chosenRotorIndex][shiftIn];
    }

    int shiftOut = (findPositionInAlphabet(wired) - offset + 26) % 26;

    cout << "Output letter for Rotor" << chosenRotors[rotorPositionIndex] << " " << Alphabet[shiftOut];
    cout << "\n";

    return Alphabet[shiftOut];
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