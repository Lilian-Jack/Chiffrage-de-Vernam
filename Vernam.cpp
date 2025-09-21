#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <random>

std::string convertir_bit(std::string chaine)
{
    std::string binaire;
    for(char c : chaine)
    {
        for(int i = 7; i >= 0; --i)
        {
            binaire += ((c >> i) & 1) + '0';
        }
    }
    return binaire;
}

std::string convertir_chaine(std::string chaineb)
{
    std::string result;
    for (size_t i = 0; i < chaineb.size(); i += 8)
    {
        std::string byte = chaineb.substr(i, 8);
        char character = static_cast<char>(std::stoi(byte, nullptr, 2));
        result += character;
    }
    return result;
}

std::string fic_to_string(std::string file)
{
    std::ifstream fic(file);
    std::string message, aux;
    message = "";
    while(std::getline(fic, aux))
    {
        message = message + aux + '\n';
    }
    return message;
}

std::string cle(int n)
{
    std::string cle = "";
    int r;
    for(int i=0; i<n; i++)
    {
        r = std::rand()%2;
        if(r==0) cle = cle + '0';
        else cle = cle + '1';
    }
    return cle;
}

std::string chiffrement(std::string message, std::string cle)
{
    int longueur = message.length();
    std::string messchiff = "";
    for(int i=0; i<longueur; i++)
    {
        if((message[i]=='0' and cle[i]=='0') or (message[i]=='1' and cle[i]=='1')) messchiff = messchiff + '0';
        else messchiff = messchiff + '1';
    }
    return messchiff;
}

std::string déchiffrement(std::string message, std::string cle)
{
    return chiffrement(message,cle);
}

void cryptage(std::string file)
{
    std::string message = fic_to_string(file);
    std::cout << "Message : " << message << std::endl;
    std::string bit = convertir_bit(message);
    std::cout << "Message sous forme de bit : " << bit << std::endl;
    std::string cles = cle(bit.length());
    std::cout << "Clé utilisé : " << cles << std::endl;
    std::string messagechiff = chiffrement(bit,cles);
    std::cout << "Message chiffré : " << messagechiff << std::endl;
    std::string messagedechiff = déchiffrement(messagechiff,cles);
    messagedechiff = convertir_chaine(messagedechiff);
    std::cout << "Message déchiffré : " << messagedechiff << std::endl;
}
int main()
{
    srand((unsigned int)time(0));
    std::string file = "message.txt";
    cryptage(file);
    return 0;
}
