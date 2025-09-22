#pragma once
class Context;

class State
{
protected:
    Context *context_;

public:
    virtual ~State() {}
    void set_context(Context *context)
    {
        this->context_ = context;
    };
    virtual void on_entry() = 0;
    virtual void on_exit() = 0;
    virtual void on_ok() = 0; // periodic work (auto "ok")
    
    // events
    virtual void on_hot() {}     // 'h'
    virtual void on_cold() {}    // 'c'
    virtual void on_failure() {} // 'f'
    virtual void on_clear() {}   // 'x' (failure cleared)
};
