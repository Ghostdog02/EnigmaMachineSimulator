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

// Window letter at which each rotor turns over the next one
const char Notch[] = "QEVJZ";

const int ROTOR_COUNT = 3;
const int LEFT = 0;
const int MIDDLE = 1;
const int RIGHT = 2;
const int ALPHABET_SIZE = 26;

void runMenu(int*, int*, int*, int*, char*, bool*, int*);
void manageMachineConfiguration(int*, int*, int*, char*, bool*, int*, int*);
void changeRingSettings(int*);
void changeChosenReflector(int*);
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
void moveRotor(int*, int*);
char rotorTransformation(int*, int*, char, int, bool, int*);
int findPositionInAlphabet(char);
void resetMachineConfigurationToDefault(int*, int*, char*, int*, int*, int*, bool*);
void handleMachineOption(int, int*, int*, int*, char*, bool*, int*, int*, bool*);
bool isLetter(char);

int main()
{
    // B(0) or C(1)
    int* chosenReflector = new int(0);

    // Left, middle, right
    int* chosenRotors = new int[ROTOR_COUNT] { 0, 1, 2 };
    int* ringSettings = new int[ROTOR_COUNT] { 0, 0, 0 };
    int* startRotorPositions = new int[ROTOR_COUNT] { 0, 0, 0 };
    char* plugboardCables = new char[ALPHABET_SIZE];
    
    int* plugboardCablesCount = new int(0);
    bool* isTracked = new bool(false);

    
    runMenu(startRotorPositions, chosenRotors, chosenReflector, plugboardCablesCount, plugboardCables, isTracked, ringSettings);

    delete[] ringSettings;
    ringSettings = nullptr;
    delete plugboardCablesCount;
    plugboardCablesCount = nullptr;
    delete[] plugboardCables;
    plugboardCables = nullptr;
    delete[] startRotorPositions;
    startRotorPositions = nullptr;
    delete isTracked;
    isTracked = nullptr;
    delete chosenReflector;
    chosenReflector = nullptr;
    delete[] chosenRotors;
    chosenRotors = nullptr;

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
    bool* hasExitedSuccessfully = new bool(false);

    do
    {
        printMachineOptions();
        int option = 0;
        cout << "> ";
        cin >> option;
        handleMachineOption(option, chosenReflector, startRotorPositions, plugboardCablesCount, plugboardCables,
            isTracked, ringSettings, chosenRotors, hasExitedSuccessfully    
        );
    } 
    while (!(*hasExitedSuccessfully));

    delete hasExitedSuccessfully;
}

void handleMachineOption(int option, int* chosenReflector, int* startRotorPositions, int* plugboardCablesCount, 
    char* plugboardCables, bool* isTracked, int* ringSettings, int* chosenRotors, bool* hasExitedSucessfully
)
{
    *hasExitedSucessfully = true;

    switch (option)
    {
        case 1:
        {
            showMachineConfiguration(chosenReflector, startRotorPositions, plugboardCablesCount,
                plugboardCables, *isTracked);
            break;
        }
        case 2:
        {
            changeChosenRotors(chosenRotors);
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
            changeChosenReflector(chosenReflector);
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
            std::cout << "Проследяването е " << (*isTracked ? "включено" : "изключено");
            break;
        }
                
        default:
            std::cout << "Грешка: въведете числа от 0 до 8 включително. Опитайте пак.\n";
            *hasExitedSucessfully = false;
            break;
    }
}

void resetMachineConfigurationToDefault(int* chosenRotors, int* plugboardCablesCount, char* plugboardCables, 
    int* startRotorPositions, int* ringSettings, int* chosenReflector, bool* isTracked
)
{
    for (int i = 0; i < ROTOR_COUNT; i++)
    {
        chosenRotors[i] = i;
        startRotorPositions[i] = 0;
        ringSettings[i] = 0;
    }

    for (int i = 0; i < *plugboardCablesCount; i++)
    {
        plugboardCables[i] = '\0';
    }

    *plugboardCablesCount = 0;

    *chosenReflector = 0;
    (*isTracked) = false;

    cout << "Настройките са нулирани\n";
}

void changeRotorRelatedSettings(int* rotorSetting, char instruction[])
{
    cout << instruction << "\n";
    cout << "> ";
    char input = '\0';
    bool hasExitedSuccessfully = true;

    do
    {
        for (int i = 0; i < ROTOR_COUNT; i++)
        {
            cin >> input;

            if (isLetter(input))
            {
                hasExitedSuccessfully = false;
                cout << "Грешка: невалиден символ е въведен, приемат се само главни латиснки букви\n";
                cout << "Пробвайте пак\n";
                break;
            }

            rotorSetting[i] = findPositionInAlphabet(input);
        }
    } 
    while (!hasExitedSuccessfully);
}

void changeRingSettings(int* ringSettings)
{
    char instruction[] = "Въведе настройка на вътрешен пръстен за ротори (ляв, среден, десен), с главни латински букви:";
    changeRotorRelatedSettings(ringSettings, instruction);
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
            *chosenReflector = inputReflector == 'B' ? 0 : 1;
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
        bool* usedLettersIndexes = new bool[ALPHABET_SIZE];
        char* currentPair = new char[3];
        cout << "plugboard (двойки букви, празен ред = без кабели):" << "\n";

        while (currentPair != "\n")
        {
            for (int i = 0; i < *plugboardCablesCount; i++)
            {
                plugboardCables[i] = '\0';
            }

            *plugboardCablesCount = 0;

            cin >> currentPair[0] >> currentPair[1];
            currentPair[2] = '\0';

            if (isLetter(currentPair[0]) || isLetter(currentPair[1]))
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
    char instruction[] = "Позиции (ляв, среден, десен):";
    changeRotorRelatedSettings(startRotorPositions, instruction);
}

void changeChosenRotors(int* startRotorPositions)
{
    cout << "Ротори (ляв, среден, десен), като въведете числа от 1 до 5 включително:" << "\n";
    cout << "> ";
    bool hasExitedSuccessfully = true;

    do
    {
        for (int i = 0; i < ROTOR_COUNT; i++)
        {
            char number = '\0';
            cin >> number;

            switch (number)
            {
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                    startRotorPositions[i] = number - '1';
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
            << (startRotorPositions[LEFT] + 1) << " "
            << (startRotorPositions[MIDDLE] + 1) << " "
            << (startRotorPositions[RIGHT] + 1) << "\n";
    }
}

void showMachineConfiguration(int* chosenReflector, int* currentPositions, int* plugboardCablesCount, 
    char* plugboardCables, bool isTracked, int* chosenRotors)
{
    cout << "Ротори (ляв, среден, десен): ";
    cout << (chosenRotors[LEFT] + 1) << " " << (chosenRotors[MIDDLE] + 1) << " " << (chosenRotors[RIGHT] + 1) << "\n";
    cout << "Рефлектор: " << ((*chosenReflector) == 0 ? 'B' : 'C');
    cout << "Позиции на роторите: " 
        << Alphabet[currentPositions[LEFT]] << " "
        << Alphabet[currentPositions[MIDDLE]] << " "
        << Alphabet[currentPositions[RIGHT]] << " " << "\n";
    cout << "Plugboard: ";

    for (int i = 0; i < *plugboardCablesCount; i += 2)
    {
        cout << plugboardCables[i] << plugboardCables[i + 1] << " ";
    }

    cout << "\n";
    cout << "Проследяване: " << (isTracked ? "включено" : "изключено") << "\n";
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
        
    for (int i = 0; i < size; i++) {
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
    int maxCharacterCount = 50; 
    char inputPath[256] = {};
    char outputPath[256] = {};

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
        
        if (isLetter(ch)) 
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

    std::cout << "Позиции на роторите преди обработката: " << Alphabet[currentRotorPositions[LEFT]] << " " 
        << Alphabet[currentRotorPositions[MIDDLE]] << " "
        << Alphabet[currentRotorPositions[RIGHT]] << "\n";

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

    std::cout << "Позиции на роторите след обработката: " << Alphabet[currentRotorPositions[LEFT]] << " " 
        << Alphabet[currentRotorPositions[MIDDLE]] << " "
        << Alphabet[currentRotorPositions[RIGHT]] << "\n";
}

char encrypt(char currentLetter, char* plugboardCables, int* plugboardCablesCount, int currentRotorPositions[],
    int* chosenRotors, int* chosenReflector, int* ringSettings)
{
    if (currentLetter >= 'a' && currentLetter <= 'z') {
            // Convert to upper case
            currentLetter = currentLetter - ('a' - 'A'); 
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
    if (!isLetter(currentLetter)) 
        return currentLetter;

    moveRotor(currentRotorPositions, chosenRotors);

    cout << "currentRotorPositions become: " << endl;

    for (int i = 0; i < ROTOR_COUNT; i++)
    {
        cout << currentRotorPositions[i] << " ";
    }
    
    cout << endl;

    if (currentLetter != ' ' && currentLetter != ',' && currentLetter != '.')
    {   
        for (int i = RIGHT; i >= LEFT; i--)
        {
            currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, i, true, ringSettings);    
        }

        cout << "\n";
        cout << "Input letter for Reflector" << " " << currentLetter << " ";
        currentLetter = reflectors[*chosenReflector][findPositionInAlphabet(currentLetter)];
        cout << "\n";
        cout << "Output letter for Reflector" << " " << currentLetter;
        cout << "\n";

        for (int i = LEFT; i <= RIGHT; i++)
        {
            currentLetter = rotorTransformation(currentRotorPositions, chosenRotors, currentLetter, i, false, ringSettings);    
        }
    }    

    return currentLetter;
}

void moveRotor(int* currentRotorPositions, int* chosenRotors)
{
    bool isMiddleAtNotch = Alphabet[currentRotorPositions[MIDDLE]] == Notch[chosenRotors[1]];
    bool isRightAtNotch = Alphabet[currentRotorPositions[RIGHT]] == Notch[chosenRotors[2]];

    if (isMiddleAtNotch)
    {
        currentRotorPositions[LEFT] = (currentRotorPositions[LEFT] + 1) % ALPHABET_SIZE;
    }

    // Double stepping on isMiddleAtNotch
    if (isMiddleAtNotch || isRightAtNotch)
    {
        currentRotorPositions[MIDDLE] = (currentRotorPositions[MIDDLE] + 1) % ALPHABET_SIZE;
    }

    currentRotorPositions[RIGHT] = (currentRotorPositions[RIGHT] + 1) % ALPHABET_SIZE;
}

char rotorTransformation(int currentRotorPositions[], int chosenRotors[], char currentLetter, int rotorPositionIndex, 
    bool isLeftDirected, int* ringSettings)
{
    cout << "\n";
    cout << "Input letter for Rotor" << chosenRotors[rotorPositionIndex] << " " << currentLetter;
    cout << "\n";

    int chosenRotorIndex = chosenRotors[rotorPositionIndex];  
    int offset = (currentRotorPositions[rotorPositionIndex] - ringSettings[rotorPositionIndex] + ALPHABET_SIZE) % ALPHABET_SIZE;

    int shiftIn = (findPositionInAlphabet(currentLetter) + offset) % ALPHABET_SIZE;
    char wired  = '\0';

    if (isLeftDirected)
    {
        wired = rotors[chosenRotorIndex][shiftIn];
    }
    else
    {
        wired = inverseRotors[chosenRotorIndex][shiftIn];
    }

    int shiftOut = (findPositionInAlphabet(wired) - offset + ALPHABET_SIZE) % ALPHABET_SIZE;

    cout << "Output letter for Rotor" << chosenRotors[rotorPositionIndex] << " " << Alphabet[shiftOut];
    cout << "\n";

    return Alphabet[shiftOut];
}

int findPositionInAlphabet(char letter)
{
    int index = 0;

    for (int i = 0; i < ALPHABET_SIZE; i++)
    {
        if (Alphabet[i] == letter)
        {
            return index;
        }

        index++;
    }

    return -1;
}

bool isLetter(char symbol)
{
    return (symbol >= 'A' && symbol <= 'Z') || (symbol >= 'a' && symbol <= 'z');
}