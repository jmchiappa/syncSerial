#include <stdint.h>
#ifndef _SYNCSERIAL_
#define _SYNCSERIAL_

#include "Arduino.h"
#include "chronos.h"

class SyncSerial {
  
  public:

    SyncSerial(uint8_t pinDataIn = NC , uint8_t pinClockIn = NC, uint8_t pinDataOut = NC , uint8_t pinClockOut = NC) {
      pinDatIn_ = pinDataIn;
      pinClkIn_ = pinClockIn;
      pinDatOut_ = pinDataOut;
      pinClkOut_ = pinClockOut;
    }

    void begin(uint8_t timeout, uint8_t length) {
      endOfReceive(timeout);
      writeLength(length);
      begin();
    }

    void begin() {
      pinMode(pinClkIn_, INPUT);
      attachInterrupt(digitalPinToInterrupt(pinClkIn_), [this](){ this->attachClockInterrupt(); } , FALLING);
      pinMode(pinDatIn_, INPUT);
      pinMode(pinDatOut_, OUTPUT);
      pinMode(pinClkOut_, OUTPUT);
      pinMode(pinClkIn_, INPUT_PULLUP);
      chronofinTransmission.attachInterrupt(timeout_, [this](){ this->chronoCallbackfinTransmission(); } );
    }

    /**
      @brief Indique le nombre de bit à écrire
      @param nbBit : nombre de bit à écrire ( <=32 )
    */
    void writeLength(uint8_t nbBit) {
      nbBit = min(32,(int)nbBit);
      nbitWrite = nbBit;
    }

    /**
      @brief Indique le timeout pour la fin de transmission en ms
      @param timeout : delai en ms, par défaut 10ms
    */
    void endOfReceive(uint8_t timeout) {
      timeout_ = timeout;
    }

    void write(uint32_t val) {
      for (uint8_t i = 0; i < nbitWrite; i++ ) {
        writeBit(bitRead(val,i));
      }
    }

    void flush() {
      nouvelleDonnee = false;
    }

    bool available() {
      return nouvelleDonnee;
    }

    uint32_t read() {
      nouvelleDonnee = false;
      return (donneeRecue);
    }

  private:

    void attachClockInterrupt(void) {
      if (!idx) {
        chronofinTransmission.start(true);
        donneeRecue = 0;
      }
      donneeRecue=(donneeRecue& ~(1<<idx)) | ( (digitalRead(pinDatIn_) & 0x01)<<idx);
      idx = idx + 1;
      chronofinTransmission.reset();
    }

    void chronoCallbackfinTransmission(void) {
      chronofinTransmission.stop();
      chronofinTransmission.reset();
      idx = 0;
      nouvelleDonnee = true;
    
    }

    void writeBit(uint8_t b) {
      digitalWrite(pinDatOut_, b);
      digitalWrite(pinClkOut_, LOW);
      delay(1);
      digitalWrite(pinClkOut_, HIGH);
    }

  // data
    uint8_t nbitWrite=8;
    uint8_t timeout_ = 10;
    bool nouvelleDonnee;
    int32_t idx;
    int32_t donneeRecue;
    int32_t sendData;
    Chronos chronofinTransmission;

    uint8_t pinDatIn_,pinClkIn_,pinDatOut_, pinClkOut_;
};

#endif // _SYNCSERIAL_