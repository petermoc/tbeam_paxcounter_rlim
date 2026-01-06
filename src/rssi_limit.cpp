#include "globals.h"
#include "configmanager.h"
#include "rssi_limit.h"

const int8_t rssi_levels[] = { 0, -65, -75, -85, -95 };
const uint8_t rssi_levels_count = sizeof(rssi_levels) / sizeof(rssi_levels[0]);
uint8_t pax_rssi_index = 0;

void rssi_init_index_from_cfg() {
  for (uint8_t i = 0; i < rssi_levels_count; i++) {
    if (cfg.rssilimit == rssi_levels[i]) {
      pax_rssi_index = i;
      return;
    }
  }
  // če cfg.rssilimit ni ena od prednastavljenih vrednosti:
  pax_rssi_index = 0;
  cfg.rssilimit = rssi_levels[pax_rssi_index];
}


/* dejansko posodobi libpax */
void rssi_apply(void) {
    struct libpax_config_t c;
    libpax_default_config(&c);

    c.wificounter = cfg.wifiscan;
    c.blecounter  = cfg.blescan;
    c.wifi_rssi_threshold = cfg.rssilimit;
    c.ble_rssi_threshold  = cfg.rssilimit;

    libpax_update_config(&c);

    ESP_LOGI(TAG, "RSSI limit applied: %d dBm", cfg.rssilimit);
}

static void apply_rssi_to_libpax() {
  libpax_config_t configuration;
  libpax_default_config(&configuration);

  // nastavi vse relevantno iz cfg (kot v main.cpp)
  //strcpy(configuration.wifi_my_country_str, WIFI_MY_COUNTRY);
  configuration.wificounter = cfg.wifiscan;
  configuration.wifi_channel_map = cfg.wifichanmap;
  configuration.wifi_channel_switch_interval = cfg.wifichancycle;
  configuration.wifi_rssi_threshold = cfg.rssilimit;

  configuration.blecounter = cfg.blescan;
  configuration.blescantime = cfg.blescantime;
  configuration.ble_rssi_threshold = cfg.rssilimit;

  int rc = libpax_update_config(&configuration);
  if (rc != 0) {
    ESP_LOGE(TAG, "libpax_update_config failed (%d)", rc);
  }
}

/* klik gumba */
void cycle_rssi_limit(void) {
  pax_rssi_index = (pax_rssi_index + 1) % rssi_levels_count;
  cfg.rssilimit = rssi_levels[pax_rssi_index];

  apply_rssi_to_libpax();   // <-- namesto libpax_set_rssi(...)
  saveConfig(false);

  ESP_LOGI(TAG, "RSSI limit set to %d dBm", cfg.rssilimit);
}