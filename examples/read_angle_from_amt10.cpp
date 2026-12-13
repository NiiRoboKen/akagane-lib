#include <Arduino.h>
#include <akagane.hpp>

namespace ak = Akagane;

constexpr ak::pin_number_t PIN_A = 25;
constexpr ak::pin_number_t PIN_B = 26;
constexpr ak::pin_number_t PIN_X = 27;
constexpr uint16_t CPR = 8192;

ak::PCNTEncoder encoder;
ak::InputPin encoder_x_pin(PIN_X);

void setup() {
  Serial.begin(9600);

  encoder.init(ak::Pin(PIN_A), ak::Pin(PIN_B), true);
  encoder_x_pin.init(
      ak::PullMode::None, []() { encoder.clear(); },
      ak::InterruptTiming::Rising);
}

void loop() {
  ak::Angle angle = ak::Angle::from_deg(360. * ((double)encoder.read() / CPR));

  Serial.println(angle.degree());
}
