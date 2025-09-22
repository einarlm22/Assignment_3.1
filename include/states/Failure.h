#pragma once
#include "State.h"

class Failure : public State {
public:
    Failure() = default;
    ~Failure() override = default;

    void on_entry() override;
    void on_exit() override;
    void on_ok() override; 

    // events
    void on_clear() override;   // 'x' (failure cleared)
};
