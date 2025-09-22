#pragma once
#include "State.h"

class Idle : public State {
public:
    Idle() = default;
    ~Idle() override = default;

    void on_entry() override;
    void on_exit() override;
    void on_ok() override; // periodic work (auto "ok")

    // events
    void on_hot() override;     // 'h'
    void on_cold() override;    // 'c'
};