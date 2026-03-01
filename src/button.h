#ifndef BUTTON_H
#define BUTTON_H

/*
 * button.h
 * --------
 * Header for the Button module.
 *
 * Encapsulates all button-related logic including:
 *  - Debounce handling (software-based)
 *  - Edge detection (fires only on press, not hold)
 *
 * Why a separate module?
 *  In professional embedded firmware, hardware peripherals
 *  are abstracted into their own modules. This makes the
 *  code reusable, testable, and easy to maintain.
 *
 * Author : Samuel Shaibu
 * Project: Arduino GPIO Controller
 */

#include <Arduino.h>

// ── Constants ────────────────────────────────────────────────
#define DEBOUNCE_DELAY_MS 50 // Ignore state changes faster than 50ms
                             // Typical mechanical bounce lasts 5–20ms

// ── Class Definition ─────────────────────────────────────────
class Button
{
public:
  /*
   * Constructor
   * @param pin  - Arduino digital pin the button is wired to
   */
  Button(uint8_t pin);

  /*
   * init()
   * Call once in setup(). Configures the pin mode.
   * We use INPUT (not INPUT_PULLUP) because we have
   * an external 10kΩ pull-up resistor on the circuit.
   */
  void init();

  /*
   * update()
   * Call every loop iteration. Samples the button pin
   * and runs the debounce state machine internally.
   * Must be called before isPressed().
   */
  void update();

  /*
   * isPressed()
   * Returns true ONCE per physical button press.
   * Detects the falling edge (HIGH → LOW transition) only.
   * Will not re-trigger while button is held down.
   *
   * @return bool - true if a fresh press was detected
   */
  bool isPressed();

private:
  uint8_t _pin;                    // Hardware pin number
  bool _lastReading;               // Raw pin reading from previous loop
  bool _stableState;               // Debounce-confirmed stable state
  bool _pressedFlag;               // True for one loop cycle on press
  unsigned long _lastDebounceTime; // Timestamp of last state change
};

#endif // BUTTON_H