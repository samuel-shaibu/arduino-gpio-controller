/*
 * button.cpp
 * ----------
 * Implementation of the Button module.
 *
 * Debounce Algorithm Used: "Delay-based debounce"
 *  - Every time the raw pin reading changes, we reset a timer.
 *  - We only accept the new state if it stays stable for
 *    DEBOUNCE_DELAY_MS milliseconds without changing again.
 *  - This cleanly filters out all mechanical bounce noise.
 *
 * Why not delay()?
 *  delay() freezes the entire CPU — nothing else runs.
 *  millis() gives us a non-blocking timestamp we can compare
 *  against. This is the standard pattern in real firmware.
 *
 * Author : Samuel Shaibu
 * Project: Arduino GPIO Controller
 */

#include "button.h"

// ── Constructor ───────────────────────────────────────────────
Button::Button(uint8_t pin)
    : _pin(pin),
      _lastReading(HIGH),  // Default HIGH (pull-up resistor holds it HIGH)
      _stableState(HIGH),  // Stable confirmed state, also starts HIGH
      _pressedFlag(false), // No press detected yet
      _lastDebounceTime(0) // No debounce timer started yet
{
}

// ── init() ────────────────────────────────────────────────────
void Button::init()
{
  pinMode(_pin, INPUT);
  // INPUT (not INPUT_PULLUP) because we use an external 10kΩ pull-up resistor.
  // The resistor keeps the pin at 5V (HIGH) by default.
  // When the button is pressed, it connects the pin to GND (LOW).
}

// ── update() ─────────────────────────────────────────────────
void Button::update()
{
  _pressedFlag = false; // Reset press flag every loop

  bool reading = digitalRead(_pin); // Sample raw pin state

  // If the reading changed from last time, restart the debounce timer
  if (reading != _lastReading)
  {
    _lastDebounceTime = millis(); // Record the time of the change
  }

  // Check if the reading has been stable long enough to be trusted
  if ((millis() - _lastDebounceTime) > DEBOUNCE_DELAY_MS)
  {

    // The reading is stable — check if it's different from our confirmed state
    if (reading != _stableState)
    {
      _stableState = reading; // Accept the new stable state

      // Falling edge detection: HIGH → LOW means button was just pressed
      if (_stableState == LOW)
      {
        _pressedFlag = true; // Signal a valid press event
      }
    }
  }

  _lastReading = reading; // Save for next loop iteration
}

// ── isPressed() ───────────────────────────────────────────────
bool Button::isPressed()
{
  return _pressedFlag;
  // This is only true for ONE loop cycle per physical press.
  // It's reset to false at the top of update() every loop.
}