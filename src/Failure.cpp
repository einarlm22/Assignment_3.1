#include "Context.h"
#include <Arduino.h>
#include "states/Failure.h"
#include "states/Idle.h"

void Failure::on_entry() {
  Serial.println("Failure: entry / start alarm");
}

void Failure::on_exit() {
  Serial.println("Failure: exit / stop alarm");
}

void Failure::on_ok() {
}

void Failure::on_clear() {
  Serial.println("Failure -(failure cleared)-> Idle");
  context_->transition_to(new Idle);
}
