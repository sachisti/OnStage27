#include <Arduino.h>
#include "rumbalib.h"
#include "prijimac.h"

#define MAX_POCET_KROKOV  29

#define POCET_POZICII 7

// prikazy
#define ZASTAV         0                  // nic
#define SIKMO          1                  // rychlost, uhol
#define OTOCKA_VPRAVO  2                  // rychlost
#define OTOCKA_VLAVO   3                  // rychlost
#define OBLUCIK_VLAVO  4                  // rychlost1, rychlost2
#define OBLUCIK_VPRAVO 5                  // rychlost1, rychlost2
#define RAMENO         6                  // index pozicie (napr. 3 => pozicia3)
#define KOCKA          7                  // timeout [ms]
#define CHODNA         8                  // x, y, timeout

#define NIC            -1

int pocet_krokov = MAX_POCET_KROKOV;

// robot s id 1
int pozicia0[6] = {53, 87, 130, 97, 126, 29};
int pozicia1[6] = {136, 56, 130, 95, 87, 27};
int pozicia2[6] = {147, 56, 128, 97, 81, 27 };
int pozicia3[6] = {147, 56, 128, 97, 135, 27};
int pozicia4[6] = {104, 78, 121, 97, 135, 27};
int pozicia5[6] = {99, 92, 141, 97, 123, 27};
int pozicia6[6] = {78, 117, 130, 97, 126, 29};   //zaciatocna pozicia   

//2 - paza

// robot s id 0
int pozicia100[6] = {58, 104, 133, 108, 21, 145};
int pozicia101[6] = {53, 129, 60, 105, 21, 145};
int pozicia102[6] = {53, 129, 60, 105, 50, 145};
int pozicia103[6] = {76, 139, 95, 105, 50, 145};
int pozicia104[6] = {46, 76, 134, 105, 50, 145};
int pozicia105[6] = {45, 70, 137, 106, 50, 145};
int pozicia106[6] = {30, 70, 122, 97, 61, 145 };   //zaciatocna pozicia robota No. 0




int *pozicie[] = { pozicia0, pozicia1, pozicia2, pozicia3, pozicia4, pozicia5, pozicia6, pozicia100, pozicia101, pozicia102, pozicia103, pozicia104, pozicia105, pozicia106 };

class Prikaz {
  public:
  unsigned long cas_kroku;
  Prikaz(unsigned long cas) { cas_kroku = cas; }
  void virtual vykonaj() { } 
};

class Vpred : public Prikaz
{
  public:
  int speed;
  Vpred(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { vpred(speed); } 
};

class Vzad : public Prikaz
{
  public:
  int speed;
  Vzad(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { vzad(speed); } 
};

class Potocka : public Prikaz
{
  public:
  int speed;
  Potocka(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { potoc(speed); } 
};

class Lotocka : public Prikaz
{
  public:
  int speed;
  Lotocka(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { lotoc(speed); } 
};

class Poblucik_maly_vpred : public Prikaz
{
  public:
  int speed;
  Poblucik_maly_vpred(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { mpoblucikvp(speed); } 
};

class Poblucik_maly_vzad : public Prikaz
{
  public:
  int speed;
  Poblucik_maly_vzad(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { mpoblucikvz(speed); } 
};

class Poblucik_velky_vpred : public Prikaz
{
  public:
  int speed;
  Poblucik_velky_vpred(unsigned long cas, int rychlost) : Prikaz(cas)
    {
     speed = rychlost;
    }
  void virtual vykonaj() { vpoblucikvp(speed); } 
};

class Poblucik_velky_vzad : public Prikaz
{
  public:
  int speed;
  Poblucik_velky_vzad(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { vpoblucikvz(speed); } 
};

class Loblucik_maly_vpred : public Prikaz
{
  public:
  int speed;
  Loblucik_maly_vpred(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { mloblucikvp(speed); } 
};

class Loblucik_maly_vzad : public Prikaz
{
  public:
  int speed;
  Loblucik_maly_vzad(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { mloblucikvz(speed); } 
};

class Loblucik_velky_vpred : public Prikaz
{
  public:
  int speed;
  Loblucik_velky_vpred(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { vloblucikvp(speed); } 
};

class Loblucik_velky_vzad : public Prikaz
{
  public:
  int speed;
  Loblucik_velky_vzad(unsigned long cas, int rychlost) : Prikaz(cas)
    {
      speed = rychlost;
    }
  void virtual vykonaj() { vloblucikvz(speed); } 
};

class Stoj : public Prikaz
{
  public:
  Stoj(unsigned long cas) : Prikaz(cas)
    {
      //sem nic
    }
  void virtual vykonaj() { stoj(); }
};

class Odpoj : public Prikaz
{
  public:
  Odpoj(unsigned long cas) : Prikaz(cas)
    {
      //som prazdny
    }
  void virtual vykonaj() { odpoj(); }
};

class Zastav : public Prikaz
{
  public:
  Zastav(unsigned long cas) : Prikaz(cas)
    {
      //nejestvujem :)
    }
  void virtual vykonaj() { zastav(); }
};

class Ruka : public Prikaz
{
  public:
  int pozicie
  Ruka(unsigned long cas, int poz) : Prikaz(cas)
    {
      pozicie = poz;
    }
  void virtual vykonaj() { ruka(); }
};

Prikaz *kroky[MAX_POCET_KROKOV]=
{
  new Vpred(2000, 255),
  new Vzad(4000, 255),
  new Stoj(6000),
  new Zastav(34000)
};
   



static int krok = 0;
static unsigned long cas_startu;

void setup_danceplan()
{
   int krok = 0;
   cas_startu = millis();
   Serial.print("dance start r");
}

void loop_danceplan()
{
   if (krok == pocet_krokov) return;

   if (millis() - cas_startu > kroky[krok]->cas_kroku)
   {
      Serial.print("krok "); Serial.println(krok);
      kroky[krok]->vykonaj();
      krok ++;
      if (krok == pocet_krokov) zastav();
   }
}
