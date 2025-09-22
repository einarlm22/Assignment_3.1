#include "Context.h"
#include <Arduino.h>
#include "states/Heating.h"
#include "states/Idle.h"
#include "states/Failure.h"

static const unsigned long HEAT_OK_MS = 3000;   // auto “ok” after 3s

void Heating::on_entry() {
  Serial.println("Heating: entry");
  started_ms_ = millis();
}

void Heating::on_exit()  {
  Serial.println("Heating: exit");
}

void Heating::on_ok() {
  if (millis() - started_ms_ >= HEAT_OK_MS) {
    Serial.println("Heating -(ok)-> Idle");
    context_->transition_to(new Idle);
  }
}

void Heating::on_failure() {
  Serial.println("Heating -(failure)-> Failure");
  context_->transition_to(new Failure);
}
