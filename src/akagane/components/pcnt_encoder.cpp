#if defined(ARDUINO) && defined(ARDUINO_ARCH_ESP32)

#include "pcnt_encoder.hpp"

void Akagane::PCNTEncoder::init(const Pin& a, const Pin& b, bool inverted) {
  const pin_number_t a_pin = a.get_pin_number();
  const pin_number_t b_pin = b.get_pin_number();

  // init unit
  const pcnt_unit_config_t unit_conf = {
      .low_limit = INT16_MIN,
      .high_limit = INT16_MAX,
  };
  ESP_ERROR_CHECK(pcnt_new_unit(&unit_conf, &this->pcnt_unit));

  // init channel a
  const pcnt_chan_config_t ch_a_conf = {
      .edge_gpio_num = inverted ? b_pin : a_pin,
      .level_gpio_num = inverted ? a_pin : b_pin,
  };
  pcnt_channel_handle_t pcnt_ch_a = nullptr;
  ESP_ERROR_CHECK(pcnt_new_channel(this->pcnt_unit, &ch_a_conf, &pcnt_ch_a));

  ESP_ERROR_CHECK(
      pcnt_channel_set_edge_action(pcnt_ch_a, PCNT_CHANNEL_EDGE_ACTION_INCREASE,
                                   PCNT_CHANNEL_EDGE_ACTION_DECREASE));
  ESP_ERROR_CHECK(
      pcnt_channel_set_level_action(pcnt_ch_a, PCNT_CHANNEL_LEVEL_ACTION_KEEP,
                                    PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

  // init channel b
  const pcnt_chan_config_t ch_b_conf = {
      .edge_gpio_num = inverted ? a_pin : b_pin,
      .level_gpio_num = inverted ? b_pin : a_pin,
  };
  pcnt_channel_handle_t pcnt_ch_b = nullptr;
  ESP_ERROR_CHECK(pcnt_new_channel(this->pcnt_unit, &ch_b_conf, &pcnt_ch_b));

  ESP_ERROR_CHECK(
      pcnt_channel_set_edge_action(pcnt_ch_b, PCNT_CHANNEL_EDGE_ACTION_DECREASE,
                                   PCNT_CHANNEL_EDGE_ACTION_INCREASE));
  ESP_ERROR_CHECK(
      pcnt_channel_set_level_action(pcnt_ch_b, PCNT_CHANNEL_LEVEL_ACTION_KEEP,
                                    PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

  pcnt_unit_enable(this->pcnt_unit);
  pcnt_unit_start(this->pcnt_unit);
  pcnt_unit_clear_count(this->pcnt_unit);
}

int16_t Akagane::PCNTEncoder::read() {
  int count;
  ESP_ERROR_CHECK(pcnt_unit_get_count(this->pcnt_unit, &count));

  return static_cast<int16_t>(count);
}

void Akagane::PCNTEncoder::clear() { pcnt_unit_clear_count(this->pcnt_unit); }

#endif
