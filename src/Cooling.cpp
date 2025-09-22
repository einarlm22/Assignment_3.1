#include "Context.h"
#include <Arduino.h>
#include "states/Cooling.h"
#include "states/Idle.h"
#include "states/Failure.h"

static const unsigned long COOL_OK_MS = 2000;  // auto “ok” after 2s

void Cooling::on_entry() {
  Serial.println("Cooling: entry");
  started_ms_ = millis();
}

void Cooling::on_exit() {
  Serial.println("Cooling: exit");
}

void Cooling::on_ok() {
  if (millis() - started_ms_ >= COOL_OK_MS) {
    Serial.println("Cooling -(ok)-> Idle");
    context_->transition_to(new Idle);
  }
}

void Cooling::on_failure() {
  Serial.println("Cooling -(failure)-> Failure");
  context_->transition_to(new Failure);
}
