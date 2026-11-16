#pragma once
#include <raylib.h>
#include <cmath>
class strelec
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
            pole[posX][posY] = 9;
        }
        else
        {
            pole[posX][posY] = 3;
        }
    }

    int CilovePole(int (&pole)[8][8], int x, int y)
    {
        if (pole[x][y] == 0)
        {
            if (abs(x - stareX) == abs(y - stareY))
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
            if (bila && (abs(x - stareX) == abs(y - stareY)))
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
            if (!bila && (abs(x - stareX) == abs(y - stareY)))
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
            break;
        case 3:
            return 3;
        }

        // kontrola z leveho horniho do praveho dolniho
        if (x - stareX == y - stareY)
        {
            for (int i = 1; i <= abs(stareX - x) - 1; i++)
            {
                if (x > stareX)
                {
                    if (pole[stareX + i][stareY + i] != 0)
                        return 0;
                }
                else if (x < stareX)
                {
                    if (pole[stareX - i][stareY - i] != 0)
                        return 0;
                }
            }
        }
        else
        { // kontrola z leveho DOLNIHO do praveho HORNIHO
            for (int i = 1; i <= abs(stareY - y) - 1; i++)
            {
                if (y > stareY)
                {
                    if (pole[stareX - i][stareY + i] != 0)
                        return 0;
                }
                else if (y < stareY)
                {
                    if (pole[stareX + i][stareY - i] != 0)
                        return 0;
                }
            }
        }

    return 1;
    }

    void VykresleniMoznehoPohybu(int (&pole)[8][8])
    {

        if (bila)
        {
            for (int i = 1; i < 9; i++)
            { // hledani z leveho HORNIHO do praveho DOLNIHO
                if (posX + i > 7 || posY + i > 7)
                { // +
                    break;
                }
                else if (pole[posX + i][posY + i] == 0)
                {
                    DrawCircle((posX + i) * 100 + 50, (posY + i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
                }
                else if (pole[posX + i][posY + i] < 7)
                {
                    DrawCircleLines((posX + i) * 100 + 50, (posY + i) * 100 + 50, 50, Fade(RED, 1.0f));
                    break;
                }
                else
                {
                    break;
                }
            }
            for (int i = 1; i < 9; i++)
            { // -
                if (posY - i < 0 || posX - i < 0)
                {
                    break;
                }
                else if (pole[posX - i][posY - i] == 0)
                {
                    DrawCircle((posX - i) * 100 + 50, (posY - i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
                }
                else if (pole[posX - i][posY - i] < 7)
                {
                    DrawCircleLines((posX - i) * 100 + 50, (posY - i) * 100 + 50, 50, Fade(RED, 1.0f));
                    break;
                }
                else
                {
                    break;
                }
            }

            for (int i = 1; i < 9; i++)
            { // hledani z leveho DOLNIHO do praveho HORNIHO
                if (posX + i > 7 || posY - i < 0)
                { // + -
                    break;
                }
                else if (pole[posX + i][posY - i] == 0)
                {
                    DrawCircle((posX + i) * 100 + 50, (posY - i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
                }
                else if (pole[posX + i][posY - i] < 7)
                {
                    DrawCircleLines((posX + i) * 100 + 50, (posY - i) * 100 + 50, 50, Fade(RED, 1.0f));
                    break;
                }
                else
                {
                    break;
                }
            }
            for (int i = 1; i < 9; i++)
            { // - +
                if (posY + i > 7 || posX - i < 0)
                {
                    break;
                }
                else if (pole[posX - i][posY + i] == 0)
                {
                    DrawCircle((posX - i) * 100 + 50, (posY + i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
                }
                else if (pole[posX - i][posY + i] < 7)
                {
                    DrawCircleLines((posX - i) * 100 + 50, (posY + i) * 100 + 50, 50, Fade(RED, 1.0f));
                    break;
                }
                else
                {
                    break;
                }
            }
        }
        else
        {
            for (int i = 1; i < 9; i++)
            { // hledani z leveho HORNIHO do praveho DOLNIHO
                if (posX + i > 7 || posY + i > 7)
                { // +
                    break;
                }
                else if (pole[posX + i][posY + i] == 0)
                {
                    DrawCircle((posX + i) * 100 + 50, (posY + i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
                }
                else if (pole[posX + i][posY] > 6)
                {
                    DrawCircleLines((posX + i) * 100 + 50, (posY + i) * 100 + 50, 50, Fade(RED, 1.0f));
                    break;
                }
                else
                {
                    break;
                }
            }
            for (int i = 1; i < 9; i++)
            { // -
                if (posY - i < 0 || posX - i < 0)
                {
                    break;
                }
                else if (pole[posX - i][posY - i] == 0)
                {
                    DrawCircle((posX - i) * 100 + 50, (posY - i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
                }
                else if (pole[posX - i][posY - i] > 6)
                {
                    DrawCircleLines((posX - i) * 100 + 50, (posY - i) * 100 + 50, 50, Fade(RED, 1.0f));
                    break;
                }
                else
                {
                    break;
                }
            }

            for (int i = 1; i < 9; i++)
            { // hledani z leveho DOLNIHO do praveho HORNIHO
                if (posX + i > 7 || posY - i < 0)
                { // + -
                    break;
                }
                else if (pole[posX + i][posY - i] == 0)
                {
                    DrawCircle((posX + i) * 100 + 50, (posY - i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
                }
                else if (pole[posX + i][posY - i] > 6)
                {
                    DrawCircleLines((posX + i) * 100 + 50, (posY - i) * 100 + 50, 50, Fade(RED, 1.0f));
                    break;
                }
                else
                {
                    break;
                }
            }
            for (int i = 1; i < 9; i++)
            { // - +
                if (posY + i > 7 || posX - i < 0)
                {
                    break;
                }
                else if (pole[posX - i][posY + i] == 0)
                {
                    DrawCircle((posX - i) * 100 + 50, (posY + i) * 100 + 50, 15, Fade(LIGHTGRAY, 0.7f));
                }
                else if (pole[posX - i][posY + i] > 6)
                {
                    DrawCircleLines((posX - i) * 100 + 50, (posY + i) * 100 + 50, 50, Fade(RED, 1.0f));
                    break;
                }
                else
                {
                    break;
                }
            }
        }
    }
};
