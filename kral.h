#pragma once
#include <raylib.h>
#include <cmath>

class kral
{
public:
    int posX;
    int posY;
    int stareX;
    int stareY;
    static Texture2D texturaCerna;
    static Texture2D texturaBila;
    static Texture2D texturaCernaVelka;
    static Texture2D texturaBilaVelka;

    bool bila;
    bool zvolena = false;



    void Vykresleni(int (&pole)[8][8])
    {

        if (bila == true)
        {
            if (zvolena)
            {
                DrawTexture(texturaBilaVelka, posX * 100, posY * 100, YELLOW);
                VykresleniMoznehoPohybu(pole);
            }
            else
            {
                DrawTexture(texturaBila, posX * 100 + 5, posY * 100, WHITE);
            }
        }
        else
        {
            if (zvolena)
            {
                DrawTexture(texturaCernaVelka, posX * 100, posY * 100, YELLOW);
                VykresleniMoznehoPohybu(pole);
            }
            else
            {
                DrawTexture(texturaCerna, posX * 100 + 5, posY * 100, WHITE);
            }
        }
    }

    void ZapisDoPole(int (&pole)[8][8])
    {

        pole[stareX][stareY] = 0;

        if (bila)
        {
            pole[posX][posY] = 11;
        }
        else
        {
            pole[posX][posY] = 5;
        }
    }

    int CilovePole(int (&pole)[8][8], int x, int y)
    {
       
    }

    int PovolenyPohyb(int (&pole)[8][8], int x, int y)
    {
        switch (CilovePole(pole, x, y))
        {
        case 0:
            return 0;
        case 1:
            return 1;
        case 3:
            return 3;
        }
    }

    void VykresleniMoznehoPohybu(int (&pole)[8][8])
    {

    }
};