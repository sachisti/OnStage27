#include <SoftwareSerial.h>
#include <math.h>
#include <Arduino.h>
#include "RUMBALIB.H"

SoftwareSerial roomba(1,2);

void setup_rumba()
{
  Serial.begin(115200);
  roomba.begin(115200);
  roomba.write(128);
  delay(250);
  Serial.println("rumba zobudena...");
  roomba.write(132);
  delay(250);
  Serial.println("plna kontrola nad rumbou ziskana!");
}

void vpred(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write(128);
  roomba.write(0);
}

void lotoc(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write(0);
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
  roomba.write(r / 256);
  roomba.write(r % 256);
  roomba.write(128);
  roomba.write(0);
}

void mloblucikvp(int speed)
{
  roomba.write(137);
  roomba.write(speed / 256);
  roomba.write(speed % 256);
  roomba.write(0);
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
  roomba.write(r / 256);
  roomba.write(r % 256);
  roomba.write(0);
  roomba.write(250);
}

void mpoblucikvz(int speed)
{
  unsigned int r = -speed;
  roomba.write(137);
  roomba.write(r / 256);
  roomba.write(r % 256);
  roomab.write(255);
  roomba.write(6);
}

void vloblucikvz(int speed)
{
  unsigned int r = -speed;
  roomba.write(137);
  roomba.write(r / 256);
  roomba.write(r % 256);
  roomba.write(3);
  roomba.write(32);
}

void vpoblucikvz(int speed)
{
  unsigned int r = -speed;
  roomba.write(137);
  roomba.write(r / 256);
  roomba.write(r % 256);
  roomba.write(252);
  roomba.write(224);
}

void stoj()
{
  roomba.write(137);
  roomba.write(0);
  roomba.write(0);
  roomba.write(128);
  roomba.write(0);
  Serial.println("rumba, nehyb sa!")
}

void odpoj()
{
  roomba.write(173);
  Serial.println("RUMBA ODPOJENA");
}

void zastav()
{
  roomba.write(133);
  Serial.println("RUMBA VYPNUTA");
}
