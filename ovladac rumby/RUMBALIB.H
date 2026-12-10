#ifndef _RUMBALIB_H_
#define _RUMBALIB_H_

#include <Arduino.h>

void setup_rumba();

void vpred(int speed);
void vzad(int speed);

void potoc(int speed);
void lotoc(int speed);

void mloblocikvp(int speed);
void mpoblucikvp(int speed);
void mloblucikvz(int speed);
void mpoblucikvz(int speed);

void vloblucikvp(int speed);
void vpoblucikvp(int speed);
void vloblucikvz(int speed);
void vpoblucikvz(int speed);

void stoj();
void odpoj();
void zastav();

#endif
