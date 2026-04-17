#include "syncSerial.h"

#define PIN_CLK_IN  D2
#define PIN_DAT_IN  D3
#define PIN_CLK_OUT D4
#define PIN_DAT_OUT D5

SyncSerial mySyncSerial(PIN_DAT_IN, PIN_CLK_IN, PIN_DAT_OUT, PIN_CLK_OUT);
uint8_t valeur = 0;

void setup() {
  // mySyncSerial.endOfReceive(5); // 5 ms de timeout
  // mySyncSerial.writeLength(4); // 4 bits à écrire
  Serial.begin(115200);
  mySyncSerial.begin(5 , 4); // delay : 5ms , write 4 bits
  mySyncSerial.flush();
}

void loop() {
  if(mySyncSerial.available()) {
    Serial.println( mySyncSerial.read() );
  }
  mySyncSerial.write(valeur++);
  delay(10);
}