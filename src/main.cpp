#include <Arduino.h>
#include <etl/vector.h>

class Config
{
public:
  // Піни LED
  static constexpr uint8_t LED_PIN_1 = LED_BUILTIN;
  static constexpr uint8_t LED_PIN_2 = 15;

  // Періоди блимання (мс)
  static constexpr uint32_t BLINK_PERIOD_1_MS = 500;
  static constexpr uint32_t BLINK_PERIOD_2_MS = 1000;
};

enum class LedState
{
  Off,
  On
};

class Led
{
public:
  explicit Led(uint8_t pin, uint32_t period)
      : pin_(pin), period_(period) {}

  void init()
  {
    pinMode(pin_, OUTPUT);
    set(LedState::Off);
  }

  void set(LedState state)
  {
    state_ = state;

    digitalWrite(
        pin_,
        state == LedState::On ? HIGH : LOW);
  }

  LedState state() const
  {
    return state_;
  }

  void blink(uint32_t currentTime)
  {
    if ((currentTime - lastToggleTime_) >= period_)
    {
      lastToggleTime_ = currentTime;

      if (state() == LedState::Off)
      {
        set(LedState::On);
      }
      else
      {
        set(LedState::Off);
      }
    }
  }

private:
  uint8_t pin_;
  uint32_t period_;
  uint32_t lastToggleTime_{0};
  LedState state_{LedState::Off};
};

// Контейнер для двох світлодіодів
etl::vector<Led, 2> leds;

void setup()
{
  leds.emplace_back(Config::LED_PIN_1,
                    Config::BLINK_PERIOD_1_MS);

  leds.emplace_back(Config::LED_PIN_2,
                    Config::BLINK_PERIOD_2_MS);

  for (auto &led : leds)
  {
    led.init();
  }
}

void loop()
{
  uint32_t currentTime = millis();

  for (auto &led : leds)
  {
    led.blink(currentTime);
  }

  // Тут можуть працювати інші задачі
}