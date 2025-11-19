#include <iostream>
#include <cstdlib>
#include <cmath>
#include <ctime>

using namespace std;

int tentativasMaximas = 5;

int createPassword()
{
    srand(time(0));
    int password = 0;
    for (int i=0;i<4;i++)
    {
        int digit = (rand()%6)+1;
        password += digit * pow(10,i);
    }
    return password;
}
int validateGuess(int guess)
{
    int fGuess = guess;
    int length = 0;
    
    while(guess % 10 != 0)
    {
        int digit = guess % 10;
        length++;
        if(digit < 1 || digit > 6)
        {
            return -1;
        }
        guess/=10;
    }

    if (length != 4)
    {
        return -1;
    }

    return fGuess;
}
int getGuess()
{
    int guess;
    cin >> guess;

    // ERROR HANDLING

    while (cin.fail() || validateGuess(guess) == -1)
    {
        cout<<"ENTRADA INVALIDA, DEVEM SER 4 DIGITOS ENTRE 1 E 6\n";
        cin.clear();
        cin.ignore(256,'\n');
        cin >> guess;
    }

    return guess;
}

int getDigitPow(int num, int i)
{
    num = num % (int) pow(10, i + 1);
    return num / (int) pow(10, i);
}

int compare(int password, int guess)
{
    int correct = 1;

    for (int i = 3; i >= 0; i--)
    {
        if (getDigitPow(password, i) == getDigitPow(guess, i))
        {
            cout << "o";
        }
        else
        {
            correct = 0;
            int found = 0;

            for (int j = 3; j >= 0; j--)
            {
                //cout << getDigitPow(password, j) << endl;
                if(getDigitPow(password, j) == getDigitPow(guess, i))
                {
                    found = 1;
                }
            }

            if (found == 1)
            {
                cout << "x";
            }
            else
            {
                cout << "_";
            }
            
        }
    }
    cout << endl;
    return correct;
}

int main()
{
    cout << "Jogo da advinhacao! Tente advinhar a senha!" << endl;
    cout << "Você tem " << tentativasMaximas << " tentativas." << endl;

    int password = createPassword();
    cout << password << endl;

    int wonGame = 0;
    for (int i = 0; i < tentativasMaximas; i++)
    {
        int guess = getGuess();
        int correct = compare(password, guess);
        if (correct == 1)
        {
            wonGame = 1;
            break;
        }
    }

    if (wonGame == 1)
    {
        cout << "Parabens, voce venceu!" << endl;
    }
    else
    {
        cout << "Você perdeu!" << endl;
    }

    
}