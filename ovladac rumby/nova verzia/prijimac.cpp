#include <Arduino.h>
#include "rumbalib.h"
#include "prijimac.h"
#include <math.h>
#include "casovac.h"

//POZNAMKA
//Potom nezabudni prepisat Serial na to,
//ako sa bude volat druha ddoska,
//idem ju teraz volat aj Svatopluk,
//lebo je pre tuto dosku, budem ju volat i Mojmir
//- to bol jeden zo synov Svatopluka,
//je najvyssim vladcom, moze mu prikazat cokolvek.
//Tato cast kniznice su proste jeho usi
//ktorymi svoje ulohy plni, jeho oci,
//ktorymi listy s rozkazmi cita, a tiez i jeho um,
//ktorym svojim udom, rumbe, rozkazuje.

#define SVATOPLUK Serial

//zaciatok prijimania
void nastartuj_prijimac()
{
  SVATOPLUK.begin(115200);
}

//prijimanie
void pocuvaj_prijimac()
{
  
}
