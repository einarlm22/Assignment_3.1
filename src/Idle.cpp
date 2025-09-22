#include "Context.h"
#include <Arduino.h>
#include "states/Idle.h"
#include "states/Cooling.h"
#include "states/Heating.h"

void Idle::on_entry() { Serial.println("Idle: entry"); }
void Idle::on_exit()  { Serial.println("Idle: exit");  }
void Idle::on_ok()    {}

void Idle::on_hot() {
  Serial.println("A too hot event occurred");
  Serial.println("Idle: exit");
  Serial.println("Idle -(too hot)-> Cooling");
  context_->transition_to(new Cooling);
}

void Idle::on_cold() {
  Serial.println("A too cold event occurred");
  Serial.println("Idle: exit");
  Serial.println("Idle -(too cold)-> Heating");
  context_->transition_to(new Heating);
}

