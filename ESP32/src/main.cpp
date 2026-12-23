#include "config.h"
#include "protocol.h"

static bool ledOn = false;

// Never waits; returns true once per debounced press
static bool buttonPressed()
{
  static bool rawLast = false;
  static bool pressed = false;
  static uint32_t changeMs = 0;

  const uint32_t now = millis();
  const bool raw = digitalRead(BUTTON_PIN) == LOW;

  if (raw != rawLast)
  {
    rawLast = raw;
    changeMs = now;
  }
  if (raw != pressed && now - changeMs >= BUTTON_DEBOUNCE_MS)
  {
    pressed = raw;
    return pressed;
  }
  return false;
}

void setup()
{
  Serial.begin(115200); // log to the PC

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial1.begin(LINK_BAUDRATE, SERIAL_8N1, LINK_RX_PIN, LINK_TX_PIN); // link to the STM32
}

void loop()
{
  if (buttonPressed())
  {
    Serial1.write(static_cast<uint8_t>(CMD_TOGGLE_LED));
    Serial.println("Button -> toggle sent to STM32");
  }

  while (Serial1.available() > 0)
  {
    if (Serial1.read() == CMD_TOGGLE_LED)
    {
      ledOn = !ledOn;
      digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
      Serial.printf("Toggle from STM32 -> LED %s\n", ledOn ? "ON" : "OFF");
    }
  }
}
