#pragma once
#include "State.h"

class Cooling : public State {
public:
    Cooling() = default;
    ~Cooling() override = default;

    void on_entry() override;
    void on_exit() override;
    void on_ok() override; 

    // events
    void on_failure() override; // 'f'
private:
    unsigned long started_ms_{0};
};
