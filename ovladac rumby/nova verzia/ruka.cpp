#include <Arduino.h>
#include <Servo.h>
#include "prijimac.h"
#include "rumbalib.h"
#include "casovac.h"

static unsigned long obnovovanie_ruky = 30;

Servo s[6];
int vybrane_servo = 0;
// TOTO TIEZ SOM ZISTIL int ciele[pocet serv] = {hocjake cisla sem daj, ake chces, no tolko kolko serv len!};

// TOTO TREBA ODLOMKOVAT PO ZAPOJENI!!! int zapojenie[sem daj pocet serv!] = {sem daj piny serv, oddelene ciarkou!};
// TOTO TIEZ!!! int pozicie[sem daj pocet serv!];
// TOTO TIEEeZ... int startovacie_poz[sem daj pocet serf] = {sem daj startovacie polohy na serva, POZOR, iba po otestovani, nech sa neodpalia!!};

void zapni_ruku()
{
  delay(1000);

  for (int i = 0; i < pocetserv; i++)
  {
    pozicie[i] = startovacie_poz[i];
    ciele[i] = pozicie[i];
  }

  for (int i = 0; i < pocet serv; i++)
  {
    s[i].attach(zapojenie[i], 500, 2500);
    s[i].write(pozicie[i]);
    delay(960);
  }

  delay(1000);

}

void ruka_posun(int ciele_ruky[])
{
  for (int i = 0; i < pocetserv; i++)
    ciele[i] = ciele_ruky[i];
}

unsigned long naposledy_zmeneny = 0;

void ruka_hyb_sa()
{
  if (millis() - naposledy_zmeneny > obnovovanie_ruky)
  {
    for (int servo = 0; servo < pocetserv; servo++)
    {
      if (pozicie[servo] > ciele[servo])
      {
        pozicie[servo]--;
        s[servo].write(pozicie[servo]);
      }
      else if (pozicie[servo] < ciele[servo])
      {
        pozicie[servo]++;
        s[servo].write(pozicie[servo]);
      }
    }
    naposledy_zmeneny = millis();
  }
}