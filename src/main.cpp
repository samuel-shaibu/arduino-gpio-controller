/*
 * main.cpp
 * --------
 * Stage 1: Interrupt-Driven GPIO Controller
 *
 * Description:
 *  A professional-grade button-controlled LED system with
 *  hardware debounce logic, edge detection, and real-time
 *  UART serial logging.
 *
 * Hardware:
 *  - Arduino Uno/Nano
 *  - 1x LED         → Pin 13 (via 330Ω resistor to GND)
 *  - 1x Push Button → Pin 2  (with 10kΩ pull-up to 5V)
 *
 * Wiring:
 *  Pin 13 ──[330Ω]──> LED(+) → LED(-) ──> GND
 *  5V ──[10kΩ]──> Pin 2 ──> [BUTTON] ──> GND
 *
 * Why Pin 2?
 *  Pin 2 is INT0 — one of only two hardware interrupt pins
 *  on the Uno. Wiring here is good practice for when we
 *  upgrade to interrupt-driven input in future stages.
 *
 * Author : Samuel Shaibu
 * Project: Arduino GPIO Controller
 * Stage  : 1 of 6
 */

#include <Arduino.h>
#include "button.h"

// ── Pin Definitions ───────────────────────────────────────────
const uint8_t LED_PIN = 13;   // Onboard LED + external LED
const uint8_t BUTTON_PIN = 2; // INT0 - interrupt capable pin

// ── Module Instances ──────────────────────────────────────────
Button button(BUTTON_PIN); // Instantiate Button object

// ── State ─────────────────────────────────────────────────────
bool ledState = false;   // Tracks current LED on/off state
uint16_t pressCount = 0; // Counts total button presses (session)

// ── Helper: Log event over Serial (UART) ─────────────────────
void logEvent(bool state, uint16_t count)
{
  Serial.print("[");
  Serial.print(millis()); // Timestamp in ms since boot
  Serial.print("ms] Press #");
  Serial.print(count);
  Serial.print(" → LED: ");
  Serial.println(state ? "ON" : "OFF");
}

// ── Setup ─────────────────────────────────────────────────────
void setup()
{
  // Configure hardware
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // Ensure LED starts OFF

  // Initialize button module
  button.init();

  // Start UART serial communication at 9600 baud
  // Open Serial Monitor in VSCode/PlatformIO at this speed
  Serial.begin(9600);

  // Startup message
  Serial.println("========================================");
  Serial.println("  Arduino GPIO Controller - Stage 1");
  Serial.println("  Author: Samuel Shaibu");
  Serial.println("========================================");
  Serial.println("System ready. Press the button.");
  Serial.println();
}

// ── Main Loop ─────────────────────────────────────────────────
void loop()
{
  // Always call update() first — runs the debounce state machine
  button.update();

  // isPressed() returns true only ONCE per physical button press
  if (button.isPressed())
  {
    ledState = !ledState;            // Toggle LED state
    digitalWrite(LED_PIN, ledState); // Apply to hardware
    pressCount++;                    // Increment press counter
    logEvent(ledState, pressCount);  // Log over UART
  }

  /*
   * NOTE: No delay() anywhere in this code.
   * The loop runs as fast as possible (~10,000+ times/sec).
   * All timing is handled non-blocking via millis() inside
   * the Button module. This is the correct embedded pattern.
   */
}