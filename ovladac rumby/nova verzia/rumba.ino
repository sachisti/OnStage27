#include "rumbalib.h"
#include "casovac.h"
#include "prijimac.h"

void setup() {
  // put your setup code here, to run once:
setup_rumba();
Serial.begin(115200);
setup_danceplan();
}

void loop() {
  // put your main code here, to run repeatedly:
loop_danceplan();                                                                                                         
}
