#include <Arduino.h>
enum State
{
    Idle,
    Heating,
    Cooling,
    Failure
};

const unsigned long OK_MS = 3000; // auto "ok" after 3 s
int dramatic_pause = 500;
unsigned long state_enter_ms = 0;

State state = State::Idle; // Define state variable and set the initial state

int c = 0; // for incoming serial data

void setup()
{
    Serial.begin(9600);        // opens serial port, sets data rate to 9600 bps
    state_enter_ms = millis(); // record the time of entering a state
}

void loop()
{
    while (1)
    {
        // send data only when you receive data:
        if (Serial.available() > 0)
        {
            // read the incoming byte:
            c = Serial.read();

            // say what you got:
            Serial.print("I received: ");
            Serial.println(c, DEC);
        }

        switch (state)
        {
        case State::Idle:
        {
            if (c == 'h')
            {
                delay(dramatic_pause);
                Serial.println("A too hot event occurred");
                delay(dramatic_pause);
                Serial.println("Idle: exit");
                delay(dramatic_pause);
                Serial.println("Idle -(too hot)-> Cooling");
                delay(dramatic_pause);
                state = State::Cooling;
                Serial.println("Cooling: entry");
                c = 0;
                // ok_ticks = OK_MS;
                state_enter_ms = millis();
            }
            else if (c == 'c')
            {
                delay(dramatic_pause);
                Serial.println("A too cold event occurred");
                delay(dramatic_pause);
                Serial.println("Idle: exit");
                delay(dramatic_pause);
                Serial.println("Idle -(too cool)-> Heating");
                delay(dramatic_pause);
                state = State::Heating;
                Serial.println("Heating: entry");
                c = 0;
                // ok_ticks = OK_MS;
                state_enter_ms = millis();
            }
            break;
        }
        case State::Cooling:
        {
            // if (ok_ticks <= 0)
            if (millis() - state_enter_ms >= OK_MS)
            {
                delay(dramatic_pause);
                Serial.println("Cooling: exit");
                delay(dramatic_pause);
                Serial.println("Cooling -(ok)-> Idle");
                delay(dramatic_pause);
                state = State::Idle;
                Serial.println("Idle: entry");
            }
            else if (c == 'f')
            {
                delay(dramatic_pause);
                Serial.println("Cooling: exit");
                delay(dramatic_pause);
                Serial.println("Cooling -(failure)-> Failure");
                delay(dramatic_pause);
                Serial.println("Failure: entry / start alarm");
                state = State::Failure;
                // ok_ticks = 0;
                c = 0;
            }
            break;
        }
        case State::Heating:
        {
            if (millis() - state_enter_ms >= OK_MS)
            {
                delay(dramatic_pause);
                Serial.println("Heating: exit");
                delay(dramatic_pause);
                Serial.println("Heating -(ok)-> Idle");
                delay(dramatic_pause);
                state = State::Idle;
                Serial.println("Idle: entry");
            }
            else if (c == 'f')
            {
                delay(dramatic_pause);
                Serial.println("Heating: exit");
                delay(dramatic_pause);
                Serial.println("Heating -(failure)-> Failure");
                delay(dramatic_pause);
                Serial.println("Failure: entry / start alarm");
                state = State::Failure;
                c = 0;
            }
            break;
        }
        case State::Failure:
        {
            if (c == 'x')
            {
                delay(dramatic_pause);
                Serial.println("Failure: exit / stop alarm");
                delay(dramatic_pause);
                Serial.println("Failure -(failure cleared)-> Idle");
                delay(dramatic_pause);
                state = State::Idle;
                Serial.println("Idle: entry");
                c = 0;
            }
            break;
        }
        }
    }
}