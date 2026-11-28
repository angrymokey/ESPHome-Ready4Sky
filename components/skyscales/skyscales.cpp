#include "esphome/core/log.h"
#include "esphome/core/application.h"
#include "esphome/core/helpers.h"
#include "skyscales.h"

#ifdef USE_ESP32

namespace esphome {
namespace skyscales {

static const char *const TAG = "SkyScales";

float SkyScales::get_setup_priority() const { return setup_priority::AFTER_BLUETOOTH; }

void SkyScales::setup() {
  auto err = esp_ble_gattc_app_register(this->app_id);
  if (err) {
    ESP_LOGE(TAG, "gattc app register failed. app_id=%d code=0x%X", this->app_id, err);
    this->mark_failed();
  }
  this->is_scales = true;
  this->set_state(r4s::DrvState::IDLE);
}

void SkyScales::dump_config() {
  ESP_LOGCONFIG(TAG, "SkyScales:");
  ESP_LOGCONFIG(TAG, "  Model: %s (type %d)", this->usr_model.c_str(), this->type);
  ESP_LOGCONFIG(TAG, "  MAC Address: %s", this->parent()->address_str(this->address).c_str());
}

void SkyScales::device_online_() {
  this->is_authorize = true;
  this->last_published_grams_ = 99999;
  ESP_LOGI(TAG, "%s connected.", this->usr_model.c_str());
}

void SkyScales::device_offline_() {
  this->is_authorize = false;
  this->last_published_grams_ = 0;
  if (this->weight_ != nullptr) {
    this->weight_->publish_state(0);
  }
  ESP_LOGI(TAG, "%s disconnected.", this->usr_model.c_str());
}

void SkyScales::sync_data_() {
  // Весы передают вес потоком Notify при взвешивании, опрос не требуется
}

void SkyScales::verify_contig_() {
  // RS-741S-E в рекламе передаёт имя "01136B", проверяем совместимость по модели пользователя
  this->conf_error = false;
  if (this->usr_model.find("RS-741S") == std::string::npos) {
    this->conf_error = true;
    ESP_LOGE(TAG, "!!! %s product and %s component are not compatible !!!", this->usr_model.c_str(), TAG);
  }
}

void SkyScales::parse_response_(uint8_t *data, int8_t data_len, uint32_t timestamp) {
  if ((this->signal_strength_ != nullptr) && (timestamp > this->update_rssi_time)) {
    this->signal_strength_->publish_state(this->rssi);
    this->update_rssi_time = timestamp + this->update_rssi_period;
  }

  if (data_len >= 7 && data[0] == 0x0C) {
    uint16_t raw_grams = (uint16_t)data[1] | ((uint16_t)data[2] << 8);
    if (raw_grams <= 5000) {
      bool is_negative = (data[6] & 0x40) != 0;
      int signed_grams = (is_negative && raw_grams > 0) ? -(int)raw_grams : (int)raw_grams;
      if (signed_grams != this->last_published_grams_) {
        this->last_published_grams_ = signed_grams;
        if (this->weight_ != nullptr) {
          this->weight_->publish_state((float)signed_grams);
        }
      }
    }
  }
}

}  // namespace skyscales
}  // namespace esphome

#endif
