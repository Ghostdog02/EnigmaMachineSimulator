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

void runMenu(int*, int*, int*, int*, char*, bool*, int*);
void manageMachineConfiguration(int*, int*, int*, char*, bool*, int*, int*);
void changeRingSettings(int*);
void changeChosenReflector();
void changePlugboardConfiguration(int*, char*);
void changeStartRotorPositions(int*);
void changeChosenRotors(int*);
void showMachineConfiguration(int*, int*, int*, char*, bool);
void printMachineOptions();
void printMenu();
void printResult(char*, char[], int);
void processInputFile(char*, int*, int*, int*, int*, int*);
void processInput(int*, int*, int*, int*, char*, int*);
char encrypt(char, char*, int*, int*, int*, int*, int*);
char mapLetterToPlugboardCable(char, char*, int*);
char rotorProcessing(int*, int*, int*, char, int*);
void moveRotor(int*, int, int*);
char rotorTransformation(int*, int*, char, int, bool, int*);
int findPositionInAlphabet(char);
void resetMachineConfigurationToDefault(int*, int*, char*, int*, int*, int*, bool*);

int main()
{
    // B(0) or C(1)
    int* chosenReflector = new int(0);

    // Left, middle, right
    int chosenRotors[3] = { 0, 1, 2 };
    int* startRotorPositions = new int[3] { 0, 0, 0 };
    bool* isTracked = new bool(false);
    
    const int MAX_CABLE_LETTERS = 26;
    int* plugboardCablesCount = new int(0);
    char* plugboardCables = new char[MAX_CABLE_LETTERS + 1];

    int* ringSettings = new int[3] { 0, 1, 2 };
    
    runMenu(startRotorPositions, chosenRotors, chosenReflector, plugboardCablesCount, plugboardCables, isTracked, ringSettings);

    delete ringSettings;
    delete plugboardCablesCount;
    delete plugboardCables;
    delete startRotorPositions;
    
    return 0;
}

void runMenu(int* startRotorPositions, int* chosenRotors, int* chosenReflector, int* plugboardCablesCount,
    char* plugboardCables, bool* isTracked, int* ringSettings)
{
    printMenu();

    do
    {
        int menuOption = 0; 
        cout << "> ";
        cin >> menuOption;

        switch (menuOption)
        {
            case 1:
            {
                processInput(startRotorPositions, chosenRotors, chosenReflector, plugboardCablesCount, 
                    plugboardCables, ringSettings);

                break;
            }
            case 2:
            {
                processInputFile(plugboardCables, plugboardCablesCount, startRotorPositions, 
                    chosenRotors, chosenReflector, ringSettings);
                break;
            }
            case 3:
            {
                manageMachineConfiguration(chosenReflector, startRotorPositions, plugboardCablesCount,
                    plugboardCables, isTracked, ringSettings, chosenRotors);   
                break;
            }
            case 4:
            {
                cout << "Вие успешно излязохте от програмата.\n";
                return;
            }    
            default:
                cout << "Грешка: Въведете число от 1 до 4 включително";
                break;
        }
    } 
    while (true);
}

void manageMachineConfiguration(int* chosenReflector, int* startRotorPositions, int* plugboardCablesCount, 
    char* plugboardCables, bool* isTracked, int* ringSettings, int* chosenRotors
)
{
    bool hasExitedSuccessfully = true;

    do
    {
        printMachineOptions();
        int input = 0;
        cout << "> ";
        cin >> input;

        switch (input)
        {
            case 1:
            {
                showMachineConfiguration(chosenReflector, startRotorPositions, plugboardCablesCount,
                    plugboardCables, isTracked);
                break;
            }
            case 2:
            {
                changeChosenRotors(startRotorPositions);
                break;
            }
            case 3:
            {
                changeStartRotorPositions(startRotorPositions);
                break;
            }
            case 4:
            {
                changePlugboardConfiguration(plugboardCablesCount, plugboardCables);
                break;
            }
            case 5:
            {
                changeChosenReflector();
                break;
            }
            case 6:
            {
                changeRingSettings(ringSettings);
                break;
            }
            case 7:
            {
                resetMachineConfigurationToDefault(chosenRotors, plugboardCablesCount, plugboardCables, startRotorPositions,
                    ringSettings, chosenReflector, isTracked
                );
                break;
            }
            case 8:
            {
                *isTracked = !(*isTracked);
                cout << "Проследяването е " << (*isTracked ? "включено" : "изключено");
                break;
            }
                    
            default:
                cout << "Грешка: въведете числа от 1 до 8 включително. Опитайте пак.\n";
                hasExitedSuccessfully = false;
                break;
        }
    } 
    while (!hasExitedSuccessfully);
}

void resetMachineConfigurationToDefault(int* chosenRotors, int* plugboardCablesCount, char* plugboardCables, 
    int* startRotorPositions, int* ringSettings, int* chosenReflector, bool* isTracked
)
{
    for (size_t i = 0; i < 3; i++)
    {
        chosenRotors[i] = 0;
        startRotorPositions[i] = 0;
        ringSettings[i] = 0;
    }

    for (size_t i = 0; i < *plugboardCablesCount; i++)
    {
        plugboardCables[i] = '\0';
    }

    *plugboardCablesCount = 0;

    chosenReflector = 0;
    (*isTracked) = false;

    cout << "Настройките са нулирани\n";
}

void changeRingSettings(int* ringSettings)
{
    cout << "Въведе настройка на вътрешен пръстен за ротори (ляв, среден, десен), с главни латински букви:" << "\n";
    char inputLetter = '\0';
    bool hasExitedSuccessfully = true;

    do
    {
        for (size_t i = 0; i < 3; i++)
        {
            cin >> inputLetter;
            int positionInAlphabet = findPositionInAlphabet(inputLetter);

            if (positionInAlphabet == -1)
            {
                hasExitedSuccessfully = false;
                cout << "Грешка: невалиден символ е въведен, приемат се само главни латиснки букви\n";
                cout << "Пробвайте пак\n";
                break;
            }

            ringSettings[i] = positionInAlphabet;
        }
    } 
    while (!hasExitedSuccessfully);
}

void changeChosenReflector(int* chosenReflector)
{
    bool hasExitedSuccessfully = true;
    char inputReflector = '\0';

    do
    {   
        inputReflector = '\0';
        cout << "Рефлектор (B или C):\n";
        cout << "> ";
        cin >> inputReflector;

        if (inputReflector != 'C' && inputReflector != 'B')
        {
            cout << "Грешка: неправилно въведен вход." << "\n";
            cout << "Опитайте пак да въведете рефлектор B Или C" << "\n";
            hasExitedSuccessfully = false;
        }
        else
        {
            *chosenReflector == 'B' ? 0 : 1;
            cout << "Рефлекторът е сменен: " << (*chosenReflector == 0 ? 'B' : 'C') << "\n";
            break;
        }
    } 
    while (!hasExitedSuccessfully);
}

void changePlugboardConfiguration(int* plugboardCablesCount, char* plugboardCables)
{
    bool hasExitedSucessfully = true;

    do
    {
        bool* usedLettersIndexes = new bool[26];
        char* currentPair = new char[3];
        cout << "plugboard (двойки букви, празен ред = без кабели):" << "\n";

        while (currentPair != "\n")
        {
            for (size_t i = 0; i < *plugboardCablesCount; i++)
            {
                plugboardCables[i] = '\0';
            }

            *plugboardCablesCount = 0;

            cin >> currentPair[0] >> currentPair[1];
            currentPair[2] = '\0';

            if (findPositionInAlphabet(currentPair[0]) == -1 || findPositionInAlphabet(currentPair[1]) == -1)
            {
                cout << "Грешка: неправилно въведен вход." << "\n";
                cout << "Опитайте пак да въведете двойките кабели" << "\n";
                hasExitedSucessfully = false;  
                break;
            }

            int firstLetterIndex = findPositionInAlphabet(currentPair[0]);
            int secondLetterIndex = findPositionInAlphabet(currentPair[1]);

            if (usedLettersIndexes[firstLetterIndex] || usedLettersIndexes[secondLetterIndex])
            {
                cout << "Двойката букви" << currentPair 
                    << "няма да бъде добавена към plugboard, \nтъй като една от тях вече е използвана" << "\n";
            }

            usedLettersIndexes[firstLetterIndex] = true;
            usedLettersIndexes[secondLetterIndex] = true;
            
            plugboardCables[*plugboardCablesCount] = *(currentPair);
            plugboardCables[(*plugboardCablesCount) + 1] = *(currentPair + 1);

            (*plugboardCablesCount) += 2;
        }

        delete currentPair;
        delete usedLettersIndexes;
    } while (!hasExitedSucessfully);
}

void changeStartRotorPositions(int* startRotorPositions)
{
    cout << "Позиции (ляв, среден, десен):" << "\n";
    cout << "> ";
    bool hasExitedCorrectly = true;

    do
    {
        for (size_t i = 0; i < 3; i++)
        {
            char letter = '\0';
            cin >> letter;

            if (findPositionInAlphabet(letter) == -1)
            {
                cout << "Грешка: неправилно въведен вход." << "\n";
                cout << "Опитайте пак да въведете три главни латински букви" << "\n";
                hasExitedCorrectly = false;
                break;
            }
            
            startRotorPositions[i] = findPositionInAlphabet(letter);
        }
    } 
    while (!hasExitedCorrectly);
}

void changeChosenRotors(int* startRotorPositions)
{
    cout << "Ротори (ляв, среден, десен), като въведете числа от 1 до 5 включително:" << "\n";
    cout << "> ";
    bool hasExitedSuccessfully = true;

    do
    {
        for (size_t i = 0; i < 3; i++)
        {
            char number = '\0';
            cin >> number;

            switch (number)
            {
                case '1':
                    startRotorPositions[i] = 1;
                    break;
                case '2':
                    startRotorPositions[i] = 2;
                    break;
                case '3':
                    startRotorPositions[i] = 3;
                    break;
                case '4':
                    startRotorPositions[i] = 4;
                    break;
                case '5':
                    startRotorPositions[i] = 5;
                    break;
                default:
                    cout << "Грешка: неправилно въведен вход." << "\n";
                    cout << "Опитайте пак да въведете три числа от 1 до 5 включително" << "\n";
                    hasExitedSuccessfully = false;
                    break;
            }

            if (!hasExitedSuccessfully)
            {
                break;
            }
        }
    } 
    while (!hasExitedSuccessfully);
    
    if (hasExitedSuccessfully)
    {
        cout << "Роторите са сменени: " 
            << startRotorPositions[0] << ""
            << startRotorPositions[1] << ""
            << startRotorPositions[2] << "" << "\n";
    }
}

void showMachineConfiguration(int* chosenReflector, int* currentPositions, int* plugboardCablesCount, 
    char* plugboardCables, bool isTracked)
{
    cout << "Ротори (ляв, среден, десен): ";
    cout << rotors[0] << " " << rotors[1] << " " << rotors[2] << "\n";
    cout << "Рефлектор: " << ((*chosenReflector) == 0 ? 'B' : 'C');
    cout << "Позиции на роторите: " 
        << Alphabet[currentPositions[0]] << " "
        << Alphabet[currentPositions[1]] << " "
        << Alphabet[currentPositions[2]] << " " << "\n";
    cout << "Plugboard: ";

    for (size_t i = 0; i < *plugboardCablesCount - 1; i++)
    {
        cout << plugboardCables[i] << plugboardCables[i + 1];
        cout << " ";
    }

    cout << "\n";
    cout << "Проследяване: " << isTracked ? "включено" : "излключено";
}

void printMachineOptions()
{
    cout << "----- НАСТРОЙКИ -----";
    cout << "1. Преглед на настройките";
    cout << "2. Промяна на роторите";
    cout << "3. Промяна на позициите на роторите";
    cout << "4. Промяна на plugboard";
    cout << "5. Промяна на рефлектора";
    cout << "6. Промяна на вътрешния пръстен";
    cout << "7. Нулиране на настройките";
    cout << "8. Проследяване на стъпките (вкл./изкл.)";
    cout << "0. Назад";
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

void processInputFile(char* plugboardCables, int* plugboardCablesCount, int currentRotorPositions[],
    int chosenRotors[], int* chosenReflector, int* ringSettings)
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
                newResult[i] = result[i];
            }

            delete[] result;
            result = newResult;
        }
        
        // TO DO Remove method and create own!!!
        if (std::isalpha(ch)) 
        {
            char encrypted = encrypt(ch, plugboardCables, plugboardCablesCount, currentRotorPositions,
                chosenRotors, chosenReflector, ringSettings);
            result[processedCount] = encrypted;
            processedCount++;
        }
    }

    in.close();

    printResult(result, outputPath, processedCount);
}

void processInput(int* currentRotorPositions, int* chosenRotors, int* chosenReflector, 
    int* plugboardCablesCount, char* plugboardCables, int* ringSettings)
{
    int inputSize = 0;
    const int MAX_INPUT = 2048;
    char input[MAX_INPUT] { 0 };
    cout << "Текст: ";
    cin >> input;

    while (input[inputSize] != '\0')
    {
        inputSize++;
    }

    std::cout << "Позиции на роторите преди обработката: " << Alphabet[currentRotorPositions[0]] << " " 
        << Alphabet[currentRotorPositions[1]] << " "
        << Alphabet[currentRotorPositions[2]] << "\n";

    for (int i = 0; i < inputSize; i++)
    {
        char currentLetter = input[i];
        
        input[i] = encrypt(currentLetter, plugboardCables, plugboardCablesCount, currentRotorPositions,
            chosenRotors, chosenReflector, ringSettings);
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

char encrypt(char currentLetter, char* plugboardCables, int* plugboardCablesCount, int currentRotorPositions[],
    int* chosenRotors, int* chosenReflector, int* ringSettings)
{
    if (currentLetter >= 'a' && currentLetter <= 'z') {
            currentLetter = currentLetter - ('a' - 'A'); // Subtract 32
        }

    currentLetter = mapLetterToPlugboardCable(currentLetter, plugboardCables, plugboardCablesCount);
    
    currentLetter = rotorProcessing(currentRotorPositions, chosenRotors, chosenReflector, currentLetter, ringSettings);

    currentLetter = mapLetterToPlugboardCable(currentLetter, plugboardCables, plugboardCablesCount);

    return currentLetter;
}

char mapLetterToPlugboardCable(char currentLetter, char* plugboardCables, int* plugboardCablesCount)
{
    for (int i = 0; i < *plugboardCablesCount; i++)
    {
        if (plugboardCables[i] == currentLetter)
        {
            if (i % 2 == 0)
            {
                currentLetter = plugboardCables[i + 1];
            }
            else
            {
                currentLetter = plugboardCables[i - 1];
            }

            break;
        }
    }

    return currentLetter;
}

char rotorProcessing(int* currentRotorPositions, int* chosenRotors, int* chosenReflector, 
    char currentLetter, int* ringSettings)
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
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, rightRotorIndex, true, ringSettings);
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, middleRotorIndex, true, ringSettings);
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, leftRotorIndex, true, ringSettings);

        cout << "\n";
        cout << "Input letter for Reflector" << " " << currentLetter << " ";
        currentLetter = reflectors[*chosenReflector][findPositionInAlphabet(currentLetter)];
        cout << "\n";
        cout << "Output letter for Reflector" << " " << currentLetter;
        cout << "\n";

        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, leftRotorIndex, false, ringSettings);
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, middleRotorIndex, false, ringSettings);
        currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, rightRotorIndex, false, ringSettings);
    }    

    return currentLetter;
}

void moveRotor(int* currentRotorPositions, int* chosenRotors)
{
    bool isMiddleAtNotch = Alphabet[currentRotorPositions[1]] == Notch[chosenRotors[1]];
    bool isRightAtNotch = Alphabet[currentRotorPositions[2]] == Notch[chosenRotors[2]];

    if (isMiddleAtNotch)
    {
        currentRotorPositions[0] = (currentRotorPositions[0] + 1) % 26;
    }

    // Double stepping on isMiddleAtNotch
    if (isMiddleAtNotch || isRightAtNotch)
    {
        currentRotorPositions[1] = (currentRotorPositions[1] + 1) % 26;
    }

    currentRotorPositions[2] = (currentRotorPositions[2] + 1) % 26;
}

char rotorTransformation(int currentRotorPositions[], int chosenRotors[], char currentLetter, int rotorPositionIndex, 
    bool isLeftDirected, int* ringSettings)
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