#include <iostream>
#include <cstdlib>
#include <cmath>
#include <ctime>

using namespace std;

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
        cout<<"INVALID ENTRY, MUST BE 4 DIGITS FROM 1 TO 6\n";
        cin.clear();
        cin.ignore(256,'\n');
        cin >> guess;
    }

    return guess;
}

int main()
{
    cout<<createPassword()<<endl;
    int guess = getGuess();
    cout<<guess;
}