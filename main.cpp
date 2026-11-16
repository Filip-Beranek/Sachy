#include <iostream>
#include <raylib.h>
#include <vector>
#include "tridy/vez.h"
#include "tridy/strelec.h"
#include "tridy/dama.h"
#include "tridy/kun.h"
#include "tridy/kral.h"


struct figurkystruct
{
    std::vector<vez> veze;
    std::vector<strelec> strelci;
    std::vector<dama> damy;
    std::vector<kun> kone;
    std::vector<kral> kralove;
};

template <typename trida>
void PridaniFigurek(int, std::vector<trida> &, int, int, bool, int (&)[8][8]);
void Sachovnice(void);
void Kresleni(figurkystruct &, int (&)[8][8]);
void ZvoleniFigurky(figurkystruct &, int (&)[8][8], int (&)[2]);
Texture2D ImageNaTexturu(const char *, bool);
void VypsaniPole(int (&)[8][8]);
int MysX(void);
int MysY(void);
void PresunFigurky(figurkystruct &, int (&)[2], int (&)[8][8]);
int BraniFigurky(figurkystruct &, int, int, int, int, int (&)[8][8], int);
template <typename trida>
int funkceBrani(std::vector<trida> &, int, int, int, int, int);
template <typename trida>
void funkcePresun(std::vector<trida> &, int, int, int (&)[2], int (&)[8][8], figurkystruct &);
template <typename trida>
void funkceVolba(std::vector<trida> &, int &, int &, int &);
void NacteniTextur(Texture2D &, Texture2D &, Texture2D &, Texture2D &, const char *, const char *);
bool kontrolaSach(figurkystruct &, int, int, int(&)[8][8]);
template <typename trida>
bool kontrolaSachFunkce(std::vector<trida> &, int, int, int(&)[8][8]);

const int vyska = 800;
const int sirka = 800;

Texture2D vez::texturaBila;
Texture2D vez::texturaBilaVelka;
Texture2D vez::texturaCerna;
Texture2D vez::texturaCernaVelka;

Texture2D strelec::texturaBila;
Texture2D strelec::texturaBilaVelka;
Texture2D strelec::texturaCerna;
Texture2D strelec::texturaCernaVelka;

Texture2D kun::texturaBila;
Texture2D kun::texturaBilaVelka;
Texture2D kun::texturaCerna;
Texture2D kun::texturaCernaVelka;

Texture2D dama::texturaBila;
Texture2D dama::texturaBilaVelka;
Texture2D dama::texturaCerna;
Texture2D dama::texturaCernaVelka;

Texture2D kral::texturaBila;
Texture2D kral::texturaBilaVelka;
Texture2D kral::texturaCerna;
Texture2D kral::texturaCernaVelka;

bool figurkaZvolena = false;
bool bilyNaTahu = true;
bool stridaniTahu = false;
int main()
{

    InitWindow(vyska, sirka, "Šachy");
    SetTargetFPS(60);

    int poleSachovnice[8][8]; // 0 - prázdné pole, 1-6 cerni, 7-12 bili  1/7=vez, 2/8=kun 3/9=strelec 4/10 = dama, 5/11 = kral, 6/12 = pesec
    for (int y = 0; y < 8; y++)
    {
        for (int x = 0; x < 8; x++)
        {
            poleSachovnice[x][y] = 0;
        }
    }
    NacteniTextur(vez::texturaBila, vez::texturaBilaVelka, vez::texturaCerna, vez::texturaCernaVelka,  "sprites/white_rook.png", "sprites/black_rook.png" );
    NacteniTextur(strelec::texturaBila, strelec::texturaBilaVelka, strelec::texturaCerna, strelec::texturaCernaVelka,  "sprites/white_bishop.png", "sprites/black_bishop.png" );
    NacteniTextur(dama::texturaBila, dama::texturaBilaVelka, dama::texturaCerna, dama::texturaCernaVelka,  "sprites/white_queen.png", "sprites/black_queen.png" );
    NacteniTextur(kun::texturaBila, kun::texturaBilaVelka, kun::texturaCerna, kun::texturaCernaVelka,  "sprites/white_knight.png", "sprites/black_knight.png" );
    NacteniTextur(kral::texturaBila, kral::texturaBilaVelka, kral::texturaCerna, kral::texturaCernaVelka,  "sprites/white_king.png", "sprites/black_king.png" );

    figurkystruct figurky;

    PridaniFigurek(2, figurky.veze, 0, 7, false, poleSachovnice);
    PridaniFigurek(2, figurky.strelci, 2, 5, false, poleSachovnice);
    PridaniFigurek(1, figurky.damy, 3, -1, false, poleSachovnice);
    PridaniFigurek(2, figurky.kone, 1, 6, false, poleSachovnice);
    PridaniFigurek(1, figurky.kralove, 4, -1, false, poleSachovnice);

    int typAindex[2];
    while (!WindowShouldClose())
    {

        Kresleni(figurky, poleSachovnice);
        if (IsMouseButtonPressed(0) == true)
        {
            VypsaniPole(poleSachovnice);
            if (figurkaZvolena)
            {
                PresunFigurky(figurky, typAindex, poleSachovnice);
                // VypsaniPole(poleSachovnice);
            }
            else
            {
                ZvoleniFigurky(figurky, poleSachovnice, typAindex);
                // VypsaniPole(poleSachovnice);
            }
        }
    }

    CloseWindow();

    return 0;
}


bool kontrolaSach(figurkystruct &figurky, int x, int y, int(&pole)[8][8])
{
    if( kontrolaSachFunkce(figurky.veze, x, y, pole)) return true;
    if( kontrolaSachFunkce(figurky.strelci, x, y, pole)) return true;
    if( kontrolaSachFunkce(figurky.damy, x, y, pole)) return true;
    if( kontrolaSachFunkce(figurky.kone, x, y, pole)) return true;
    return false;
}

template <typename trida>
bool kontrolaSachFunkce(std::vector<trida> &vektor, int x, int y, int(&pole)[8][8])
{
    
    for(int i = 0; i < vektor.size(); i++)
    {
       if(vektor[i].PovolenyPohyb(pole, x, y) == 1)
       {
        return true;
       }
    }
}


void NacteniTextur(Texture2D &texturaBila, Texture2D &texturaBilaVelka, Texture2D &texturaCerna, Texture2D &texturaCernaVelka, const char *bila, const char *cerna)
{
    texturaBila = ImageNaTexturu(bila, false);
    texturaCerna = ImageNaTexturu(cerna, false);
    texturaBilaVelka = ImageNaTexturu(bila, true);
    texturaCernaVelka = ImageNaTexturu(cerna, true);
}

void Sachovnice()
{
    for (int y = 0; y < 800; y += 100)
    {

        for (int x = 0; x < 800; x += 100)
        {

            if (y % 200 == 0)
            {

                if (x % 200 == 0)
                {

                    DrawRectangle(x, y, sirka / 8, vyska / 8, WHITE);
                }
                else
                {

                    DrawRectangle(x, y, sirka / 8, vyska / 8, BLACK);
                }
            }
            else
            {

                if (x % 200 != 0)
                {

                    DrawRectangle(x, y, sirka / 8, vyska / 8, WHITE);
                }
                else
                {

                    DrawRectangle(x, y, sirka / 8, vyska / 8, BLACK);
                }
            }
        }
    }
}

void Kresleni(figurkystruct &figurky, int (&pole)[8][8])
{
    BeginDrawing();

    Sachovnice();
    for (int i = 0; i < figurky.veze.size(); i++)
        figurky.veze[i].Vykresleni(pole);
    for (int i = 0; i < figurky.strelci.size(); i++)
        figurky.strelci[i].Vykresleni(pole);
    for (int i = 0; i < figurky.damy.size(); i++)
        figurky.damy[i].Vykresleni(pole);
    for (int i = 0; i < figurky.kone.size(); i++)
        figurky.kone[i].Vykresleni(pole);
    for (int i = 0; i < figurky.kralove.size(); i++)
        figurky.kralove[i].Vykresleni(pole);
    EndDrawing();
}

Texture2D ImageNaTexturu(const char *cesta, bool velka)
{

    Image obrazek = LoadImage(cesta);
    if (velka)
    {
        ImageResize(&obrazek, vyska / 8, sirka / 8);
    }
    else
    {
        ImageResize(&obrazek, vyska / 8 - 10, sirka / 8 - 10);
    }
    return LoadTextureFromImage(obrazek);
}

template <typename trida>
void PridaniFigurek(int pocet, std::vector<trida> &vektor, int x1, int x2, bool jePesec, int (&pole)[8][8])
{

    for (int i = 0; i < pocet; i++)
    {
        vektor.push_back(trida());
        vektor[i].bila = false;
    }
    if (jePesec == true)
    {
    }
    else if (x2 > -1)
    {
        vektor[0].posX = x1;
        vektor[0].posY = 0;
        vektor[0].stareX = x1;
        vektor[0].stareY = 0;
        vektor[0].ZapisDoPole(pole);
        vektor[1].posX = x2;
        vektor[1].posY = 0;
        vektor[1].stareX = x2;
        vektor[1].stareY = 0;
        vektor[1].ZapisDoPole(pole);
    }
    else
    {
        vektor[0].posX = x1;
        vektor[0].posY = 0;
        vektor[0].stareX = x1;
        vektor[0].stareY = 0;
        vektor[0].ZapisDoPole(pole);
    }
    int velikost = vektor.size();
    for (int i = 0; i < pocet; i++)
    {
        vektor.push_back(trida());
        vektor[i + velikost].bila = true;
    }
    if (jePesec == true)
    {
    }
    else if (x2 > -1)
    {
        vektor[2].posX = x1;
        vektor[2].posY = 7;
        vektor[2].stareX = x1;
        vektor[2].stareY = 7;
        vektor[2].ZapisDoPole(pole);
        vektor[3].posX = x2;
        vektor[3].posY = 7;
        vektor[3].stareX = x2;
        vektor[3].stareY = 7;
        vektor[3].ZapisDoPole(pole);
    }
    else
    {
        vektor[1].posX = x1;
        vektor[1].posY = 7;
        vektor[1].stareX = x1;
        vektor[1].stareY = 7;
        vektor[1].ZapisDoPole(pole);
    }
}

void VypsaniPole(int (&pole)[8][8])
{ // do konzole
    for (int y = 0; y < 8; y++)
    {
        for (int x = 0; x < 8; x++)
        {
            std::cout << pole[x][y] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void ZvoleniFigurky(figurkystruct &figurky, int (&pole)[8][8], int (&typAindex)[2])
{
    int x = MysX();
    int y = MysY();

    int index;
    if ((pole[x][y] > 6 && !bilyNaTahu) || (pole[x][y] < 7 && bilyNaTahu))
    {
        if (stridaniTahu)
            return;
    }

    switch (pole[x][y])
    {
    case 1:
    case 7:
        funkceVolba(figurky.veze, index, x, y);
        break;

    case 2:
    case 8:
        funkceVolba(figurky.kone, index, x, y);
        break;

    case 3:
    case 9:
        funkceVolba(figurky.strelci, index, x, y);
        break;

    case 4:
    case 10:
        funkceVolba(figurky.damy, index, x, y);
        break;
    }
    typAindex[0] = pole[x][y];
    typAindex[1] = index;
}
template <typename trida>
void funkceVolba(std::vector<trida> &vektor, int &index, int &x, int &y)
{
    for (index = 0; index < vektor.size(); index++)
    {

        if (vektor[index].posX == x && vektor[index].posY == y)
        {
            vektor[index].zvolena = true;
            figurkaZvolena = true;
            vektor[index].stareX = x;
            vektor[index].stareY = y;
            return;
        }
    }
}

void PresunFigurky(figurkystruct &figurky, int (&typAindex)[2], int (&pole)[8][8])
{
    int x = MysX();
    int y = MysY();

    switch (typAindex[0])
    {
    case 1:
    case 7:
    {
        funkcePresun(figurky.veze, x, y, typAindex, pole, figurky);
        break;
    }
    case 2:
    case 8:
    {
        funkcePresun(figurky.kone, x, y, typAindex, pole, figurky);
        break;
    }

    case 3:
    case 9:
    {
        funkcePresun(figurky.strelci, x, y, typAindex, pole, figurky);

        break;
    }
    case 4:
    case 10:

    {
        funkcePresun(figurky.damy, x, y, typAindex, pole, figurky);
        break;
    }
    }
}
template <typename trida>
void funkcePresun(std::vector<trida> &vektor, int x, int y, int (&typAindex)[2], int (&pole)[8][8], figurkystruct &figurky)
{
    int povoleny = vektor[typAindex[1]].PovolenyPohyb(pole, x, y);
    if (povoleny == 3) // zmena volby vektor
    {
        vektor[typAindex[1]].zvolena = false;
        figurkaZvolena = false;

        if (!(vektor[typAindex[1]].posX == x && vektor[typAindex[1]].posY == y))
        {
            ZvoleniFigurky(figurky, pole, typAindex);
        }
        return;
    }
    if (povoleny == 0)
    {
        vektor[typAindex[1]].posX = vektor[typAindex[1]].stareX;
        vektor[typAindex[1]].posY = vektor[typAindex[1]].stareY;
        vektor[typAindex[1]].ZapisDoPole(pole);
        return;
    }
    int i = typAindex[1];
    if (pole[x][y] != 0)
    {
        i = BraniFigurky(figurky, x, y, vektor[typAindex[1]].posX, vektor[typAindex[1]].posY, pole, typAindex[1]);
    }
    vektor[i].posX = x;
    vektor[i].posY = y;
    vektor[i].zvolena = false;
    figurkaZvolena = false;
    vektor[i].ZapisDoPole(pole);
    bilyNaTahu = !bilyNaTahu;
}

int MysX()
{
    int x;
    if (GetMouseX() < 100)
    {
        x = 0;
    }
    else if (GetMouseX() < 200)
    {
        x = 1;
    }
    else if (GetMouseX() < 300)
    {
        x = 2;
    }
    else if (GetMouseX() < 400)
    {
        x = 3;
    }
    else if (GetMouseX() < 500)
    {
        x = 4;
    }
    else if (GetMouseX() < 600)
    {
        x = 5;
    }
    else if (GetMouseX() < 700)
    {
        x = 6;
    }
    else if (GetMouseX() < 800)
    {
        x = 7;
    }

    return x;
}

int MysY()
{
    int y;
    if (GetMouseY() < 100)
    {
        y = 0;
    }
    else if (GetMouseY() < 200)
    {
        y = 1;
    }
    else if (GetMouseY() < 300)
    {
        y = 2;
    }
    else if (GetMouseY() < 400)
    {
        y = 3;
    }
    else if (GetMouseY() < 500)
    {
        y = 4;
    }
    else if (GetMouseY() < 600)
    {
        y = 5;
    }
    else if (GetMouseY() < 700)
    {
        y = 6;
    }
    else if (GetMouseY() < 800)
    {
        y = 7;
    }

    return y;
}

int BraniFigurky(figurkystruct &figurky, int x, int y, int stareX, int stareY, int (&pole)[8][8], int index)
{

    switch (pole[x][y])
    {
    case 1:
    case 7:
        return funkceBrani(figurky.veze, x, y, stareX, stareY, index);

    case 2:
    case 8:
        return funkceBrani(figurky.kone, x, y, stareX, stareY, index);

    case 3:
    case 9:

        return funkceBrani(figurky.strelci, x, y, stareX, stareY, index);

    case 4:
    case 10:

        return funkceBrani(figurky.damy, x, y, stareX, stareY, index);
    }
}

template <typename trida>
int funkceBrani(std::vector<trida> &vektor, int x, int y, int stareX, int stareY, int index)
{
    for (int i = 0; i < vektor.size(); i++)
    {
        if (vektor[i].posX == x && vektor[i].posY == y)
        {
            vektor.erase(vektor.begin() + i);
            break;
        }
    }

    for (int i = 0; i < vektor.size(); i++)
    {
        if (vektor[i].posX == stareX && vektor[i].posY == stareY)
        {
            return i;
        }
    }

    return index;
}
