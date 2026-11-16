#pragma once
#include <raylib.h>
#include <cmath>
class kun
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

        if (bila == true)
        {
            pole[posX][posY] = 8;
        }
        else
        {
            pole[posX][posY] = 2;
        }
    }

    int CilovePole(int (&pole)[8][8], int x, int y)
    {
        if (pole[x][y] == 0)
        {
            if ((abs(x - stareX) == 1 && abs(y - stareY) == 2) || (abs(x - stareX) == 2 && abs(y - stareY) == 1))
            {

                return 1;
            }
            else
            {
                return 0;
            }
        }
        else if (pole[x][y] < 7)
        {
            if (bila && ((abs(x - stareX) == 1 && abs(y - stareY) == 2) || (abs(x - stareX) == 2 && abs(y - stareY) == 1)))
            {
                return 1;
            }
            else if (!bila)
            {
                return 3;
            }
            else
            {
                return 0;
            }
        }
        else if (pole[x][y] > 6)
        {
            if (!bila && (abs(x - stareX) == 1 && abs(y - stareY) == 2) || (abs(x - stareX) == 2 && abs(y - stareY) == 1))
            {
                return 1;
            }
            else if (bila)
            {
                return 3;
            }
            else
            {
                return 0;
            }
        }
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
        int x = posX + 1;
        int y = posY - 2;
        koleckaDoPrava(x, y, pole);

        x = posX - 2;
        y = posY + 1;
        koleckaDoPrava(x, y, pole);
        x = posX - 1;
        y = posY - 2;
        koleckaDoLeva(x, y, pole);
        x = posX + 2;
        y = posY + 1;
        koleckaDoLeva(x, y, pole);
    }

    void koleckaDoPrava(int &x, int &y, int (&pole)[8][8])
    {
        for (int i = 0; i < 2; i++)
        {
            if (pole[x + i][y + i] == 0)
            {

                DrawCircle((x + i) * 100 + 50, (y + i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
            }
            else if (pole[x + i][y + i] < 7)
            {
                if (bila)
                {
                    DrawCircleLines((x + i) * 100 + 50, (y + i) * 100 + 50, 50, Fade(RED, 1.0f));
                }
            }
            else if (pole[x + i][y + i] > 6)
            {
                if (!bila)
                {
                    DrawCircleLines((x + i) * 100 + 50, (y + i) * 100 + 50, 50, Fade(RED, 1.0f));
                }
            }
        }
    }

    void koleckaDoLeva(int &x, int &y, int (&pole)[8][8])
    {
        for (int i = 0; i < 2; i++)
        {
            if (pole[x - i][y + i] == 0)
            {

                DrawCircle((x - i) * 100 + 50, (y + i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
            }
            else if (pole[x + i][y + i] < 7)
            {
                if (bila)
                {
                    DrawCircleLines((x - i) * 100 + 50, (y + i) * 100 + 50, 50, Fade(RED, 1.0f));
                }
            }
            else if (pole[x + i][y + i] > 6)
            {
                if (!bila)
                {
                    DrawCircleLines((x - i) * 100 + 50, (y + i) * 100 + 50, 50, Fade(RED, 1.0f));
                }
            }
        }
    }
};
