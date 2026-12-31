#include <SoftwareSerial.h>
#include <math.h>
#include <Arduino.h>
#include "rumbalib.h"
#include "casovac.h"

SoftwareSerial roomba(4,3);

void setup_rumba()
{
  roomba.begin(115200);
  pinMode(4, INPUT);
  pinMode(3, OUTPUT);
  roomba.write(128);
  delay(250);
//  Serial.println("rumba zobudena...");
  roomba.write(132);
  delay(250);
//  Serial.println("plna kontrola nad rumbou ziskana!");
}

void vpred(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write(128);
  roomba.write((int)0);
}

void lotoc(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write((int)0);
  roomba.write(1);
}

void potoc(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write(255);
  roomba.write(255);
}

void vzad(int speed)
{
  unsigned int r = -speed;
  roomba.write(137);
  roomba.write((r >> 8) & 255);
  roomba.write(r % 256);
  roomba.write(128);
  roomba.write((int)0);
}

void mloblucikvp(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write((int)0);
  roomba.write(250);
}

void mpoblucikvp(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write(255);
  roomba.write(6);
}

void vloblucikvp(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write(3);
  roomba.write(32);
}

void vpoblucikvp(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write(252);
  roomba.write(224);
}

void mloblucikvz(int speed)
{
  unsigned int r = -speed;
  roomba.write(137);
  roomba.write((r >> 8) & 255);
  roomba.write(r % 256);
  roomba.write((int)0);
  roomba.write(250);
}

void mpoblucikvz(int speed)
{
  unsigned int r = -speed;
  roomba.write(137);
  roomba.write((r >> 8) & 255);
  roomba.write(r % 256);
  roomba.write(255);
  roomba.write(6);
}

void vloblucikvz(int speed)
{
  unsigned int r = -speed;
  roomba.write(137);
  roomba.write((r >> 8) & 255);
  roomba.write(r % 256);
  roomba.write(3);
  roomba.write(32);
}

void vpoblucikvz(int speed)
{
  unsigned int r = -speed;
  roomba.write(137);
  roomba.write((r >> 8) & 255);
  roomba.write(r % 256);
  roomba.write(252);
  roomba.write(224);
}

void stoj()
{
  roomba.write(137);
  roomba.write((int)0);
  roomba.write((int)0);
  roomba.write(128);
  roomba.write((int)0);
//  Serial.println("rumba, nehyb sa!");
}

void odpoj()
{
  roomba.write(173);
//  Serial.println("RUMBA ODPOJENA");
}

void zastav()
{
  roomba.write(133);
//  Serial.println("RUMBA VYPNUTA");
}

void nartest()
{
  roomba.write(142);
  roomba.write(7);
  while (!roomba.available()) 
  {
    /*placeholder*/
  }
  int bumpers = roomba.read();
  int l = bumpers & 2;
  int r = bumpers & 1;
}