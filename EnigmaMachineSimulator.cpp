#include <iostream>

using namespace std;

int main()
{
    const char Alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
    const char FirstRotor[] = "EKMFLGDQVZNTOWYHXUSPAIBRCJ";
    const char SecondRotor[] = "AJDKSIRUXBLHWTMCQGZNPYFVOE";
    const char ThirdRotor[] = "BDFHJLCPRTXVZNYEIWGAKMUSQO";
    const char FourthRotor[] = "ESOVPZJAYQUIRHXLNFTGKDCMWB";
    const char FifthRotor[] = "VZBRGITYUPSDNHLXAWMJQOFECK";
    
    const char ReflectorB[] = "YRUHQSLDPXNGOKMIEBFZCWVJAT";
    const char ReflectorC[] = "FVPJIAOYEDRZXWGCTKUQSBNMHL";

    char chosenReflector = 'B';
    int chosenRotors[3] = { 1, 2, 3 };
    char starRotorPositions[3] = { 'A', 'A', 'A' };

    // Letter Upon Each Rotor turns 
    const char Notch[] = { 'Q', 'E', 'V', 'J', 'Z' };

    
    cout << "Позиции на роторите преди обработката: " 
        << starRotorPositions[0] << " " << starRotorPositions[1] << " " << starRotorPositions[2] << "\n";

    cout << "Текст: ";
    

    return 0;
}