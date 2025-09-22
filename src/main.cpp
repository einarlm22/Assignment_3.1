#include <Arduino.h>
#include "Context.h"
#include "states/Idle.h" // starts in Idle


static Context* sm = nullptr; // the state machine
static const unsigned long LOOP_MS = 25;

static void dispatchChar(int c) {
  switch (c) {
    case 'h': sm->hot(); // too hot
    break;   
    
    case 'c': sm->cold(); // too cold
    break;
    
    case 'f': sm->failure(); // failure
    break;
    
    case 'x': sm->clear_fail(); // clear failure
    break;
    
    default: 
    break;
  }
}

int c = 0;

void setup() {
  Serial.begin(9600);
  sm = new Context(new Idle, 3000UL);  // start in Idle
}

void loop() {
  while (Serial.available()) {
    c = Serial.read();

    // say what you got:
    Serial.print("I received: ");
    Serial.println(c, DEC);
    dispatchChar(c);
  }

  // auto 'ok' back to Idle
  sm->ok();

  delay(LOOP_MS); // small delay
}
