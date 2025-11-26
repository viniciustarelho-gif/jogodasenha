#include <iostream>
#include <cstdlib>
#include <cmath>
#include <ctime>

using namespace std;

int tentativasMaximas = 5;

int criaSenha()
{
    srand(time(0));
    int senha = 0;
    for (int i=0;i<4;i++)
    {
        int digito = (rand()%6)+1;
        senha += digito * pow(10,i);
    }
    return senha;
}
int validaChute(int chute)
{
    int chuteValidado = chute;
    int tamanho = 0;
    
    while(chute % 10 != 0)
    {
        int digito = chute % 10;
        tamanho++;
        if(digito < 1 || digito > 6)
        {
            return -1;
        }
        chute/=10;
    }

    if (tamanho != 4)
    {
        return -1;
    }

    return chuteValidado;
}
int pegaChute()
{
    int chute;
    cin >> chute;

    // LIDA COM ERROS

    while (cin.fail() || validaChute(chute) == -1)
    {
        cout<<"ENTRADA INVALIDA, DEVEM SER 4 DIGITOS ENTRE 1 E 6\n";
        cin.clear();
        cin.ignore(256,'\n');
        cin >> chute;
    }

    return chute;
}

int pegaDigito(int num, int i)
{
    num = num % (int) pow(10, i + 1);
    return num / (int) pow(10, i);
}

int compara(int senha, int chute)
{
    int correto = 1;

    for (int i = 3; i >= 0; i--)
    {
        if (pegaDigito(senha, i) == pegaDigito(chute, i))
        {
            cout << "o";
        }
        else
        {
            correto = 0;
            int encontrou = 0;

            for (int j = 3; j >= 0; j--)
            {
                if(pegaDigito(senha, j) == pegaDigito(chute, i))
                {
                    encontrou = 1;
                }
            }

            if (encontrou == 1)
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
    return correto;
}

int main()
{
    cout << "Jogo da advinhacao! Tente advinhar a senha!" << endl;
    cout << "Você tem " << tentativasMaximas << " tentativas." << endl;

    int senha = criaSenha();
    // mostra a senha para fins de teste
    //cout << senha << endl;

    int venceuJogo = 0;
    for (int i = 0; i < tentativasMaximas; i++)
    {
        int chute = pegaChute();
        int correto = compara(senha, chute);
        if (correto == 1)
        {
            venceuJogo = 1;
            break;
        }
    }

    if (venceuJogo == 1)
    {
        cout << "Parabens, voce venceu!" << endl;
    }
    else
    {
        cout << "Você perdeu!" << endl;
    }

    
}