#pragma once

#include "esphome/core/component.h"
#include "esphome/core/helpers.h"
#include "esphome/components/sensor/sensor.h"
#include "../ready4sky/ready4sky.h"

#ifdef USE_ESP32

#include <string>
#include <esp_gap_ble_api.h>
#include <esp_gattc_api.h>
#include <esp_bt_defs.h>

namespace esphome {
namespace skyscales {

namespace r4s = esphome::ready4sky;

class SkyScales : public r4s::R4SDriver, public Component {
  public:
    float get_setup_priority() const override;
    void setup() override;
    void dump_config() override;

    void set_weight(sensor::Sensor *weight) { this->weight_ = weight; }
    void set_signal_strength(sensor::Sensor *signal_strength) { this->signal_strength_ = signal_strength; }

  protected:
    void parse_response_(uint8_t *data, int8_t data_len, uint32_t timestamp) override;
    void device_online_() override;
    void device_offline_() override;
    void sync_data_() override;
    void verify_contig_() override;

    sensor::Sensor *weight_{nullptr};
    sensor::Sensor *signal_strength_{nullptr};
    int last_published_grams_{99999};
};

}  // namespace skyscales
}  // namespace esphome
#endif
