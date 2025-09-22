#pragma once
#include <Arduino.h>
#include "State.h"

class Context
{
  /**
   * @var State A reference to the current state of the Context.
   */

private:
  State *state_;
  unsigned long entered_ms_;
  unsigned long ok_ms_;

public:
  Context(State *state,unsigned long ok_ms) : state_(nullptr), ok_ms_(ok_ms)
  {
    this->transition_to(state);
    entered_ms_ = millis();
  }

  ~Context()
  {
    delete state_;
  }

  /**
   * The Context allows changing the State object at runtime.
   */

  void transition_to(State *state)
  {
    if (this->state_ != nullptr)
    {
      this->state_->on_exit();
      delete this->state_;
    }

    this->state_ = state;

    this->state_->set_context(this);

    this->state_->on_entry();

    entered_ms_ = millis();
  }

  /**
   * The Context delegates part of its behavior to the current State object.
   */

  void ok()
  {
    this->state_->on_ok();
  }
  void hot()
  {
    this->state_->on_hot();
  }
  void cold()
  {
    this->state_->on_cold();
  }
  void failure()
  {
    this->state_->on_failure();
  }
  void clear_fail()
  {
    this->state_->on_clear();
  }


};