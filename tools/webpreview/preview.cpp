// esp32-S3-ws4-boat v1.2.0
/* Screenshot harness: the real UI code with example data, rendered by LVGL on a PC */
#include "app.h"
#include <sys/time.h>
#include <WiFi.h>
#include "mbedtls/aes.h"
#include "n2k_bus.h"
#include "n2k_data.h"
#include "n2k_settings.h"
#include "n2k_limits.h"
#include "ui_n2k_settings.h"
/* ---------------- platform stubs ---------------- */
EspClass ESP;
void EspClass::restart() {}
WiFiClass WiFi;
wl_status_t WiFiClass::status() { return WL_CONNECTED; }
static uint32_t ms = 200000;
unsigned long millis() { return ms; }
void delay(unsigned long d) { ms += d; }
uint32_t esp_random() { return 4; }
void esp_deep_sleep_start() {}
void *heap_caps_malloc(size_t n, uint32_t) { return malloc(n); }
void *heap_caps_calloc(size_t n, size_t s, uint32_t) { return calloc(n, s); }
/* internal RAM free, as the server sees it: PREVIEW_FREE=8000 tries the low-memory path */
size_t heap_caps_get_free_size(uint32_t) { const char *e = getenv("PREVIEW_FREE"); return e ? atoi(e) : 40000; }
SemaphoreHandle_t xSemaphoreCreateMutex() { static int x; return &x; }
int xSemaphoreTake(SemaphoreHandle_t, uint32_t) { return 1; }
int xSemaphoreGive(SemaphoreHandle_t) { return 1; }
size_t strlcpy(char *d, const char *s, size_t n) { size_t l = strlen(s); if (n) { size_t c = l < n - 1 ? l : n - 1; memcpy(d, s, c); d[c] = 0; } return l; }
size_t strlcat(char *d, const char *s, size_t n) { size_t l = strlen(d); return l + strlcpy(d + l, s, n > l ? n - l : 0); }
bool Preferences::begin(const char *, bool) { return true; }
void Preferences::end() {}
bool Preferences::clear() { return true; }
bool Preferences::getBool(const char *, bool d) { return d; }
size_t Preferences::getBytes(const char *, void *, size_t) { return 0; }
size_t Preferences::getBytesLength(const char *) { return 0; }
float Preferences::getFloat(const char *, float d) { return d; }
int32_t Preferences::getInt(const char *, int32_t d) { return d; }
size_t Preferences::getString(const char *, char *b, size_t n) { if (n) b[0] = 0; return 0; }
String Preferences::getString(const char *, String d) { return d; }
uint8_t Preferences::getUChar(const char *, uint8_t d) { return d; }
bool Preferences::isKey(const char *) { return false; }
size_t Preferences::putBytes(const char *, const void *, size_t n) { return n; }
size_t Preferences::putUChar(const char *, uint8_t) { return 1; }
size_t Preferences::putString(const char *, const char *) { return 1; }
size_t Preferences::putBool(const char *, bool) { return 1; }
size_t Print::write(const uint8_t *, size_t n) { return n; }
fs::File fs::FS::open(const char *, const char *, bool) { return fs::File(); }
void fs::File::close() {}
fs::File::operator bool() const { return false; }
size_t fs::File::read(uint8_t *, size_t) { return 0; }
size_t fs::File::size() { return 0; }
int mbedtls_aes_setkey_enc(mbedtls_aes_context *, const unsigned char *, unsigned) { return 0; }
int mbedtls_aes_crypt_ecb(mbedtls_aes_context *, int, const unsigned char[16], unsigned char[16]) { return 0; }
void mbedtls_aes_init(mbedtls_aes_context *) {}
void mbedtls_aes_free(mbedtls_aes_context *) {}
/* ---------------- firmware stubs ---------------- */
void logf(const char *fmt, ...) {  // the board's log goes to the terminal
  va_list ap;
  va_start(ap, fmt);
  vfprintf(stderr, fmt, ap);
  va_end(ap);
  fputc('\n', stderr);
}
void log_fault(const char *, ...) {}
void serf(const char *, ...) {}
void serln(const char *) {}
void serial_apply() {}
bool board_battery(float *v, int *p, bool *c) { *v = 4.12f; *p = 92; *c = false; return true; }
const char *csv_status() { return "Not started"; }
bool power_on_battery() { return false; }
void power_set_saving(bool) {}
void sd_card_info(char *o, size_t n) { strlcpy(o, "SDHC card, 212 MB used of 3781 MB", n); }
static fs::FS fake_fs;
fs::FS &sd_fs() { return fake_fs; }
int sd_log_delete_old() { return 0; }
bool sd_log_mount() { return true; }
const char *sd_log_name() { return "/boat.log"; }
bool sd_log_new_file() { return true; }
bool sd_log_ok() { return true; }
bool sd_log_probe() { return true; }
size_t sd_log_size() { return 182 * 1024; }
const char *sd_log_status() { return "Logging to /boat.log (card 3781 MB, SPI)"; }
void sd_log_unmount() {}
void set_backlight(uint8_t) {}
bool settings_backup() { return true; }
bool settings_restore() { return true; }
int board_charger_stat() { return 0; }
void board_release_power() {}
/* NMEA 2000 bus (n2k_bus.cpp needs the CAN libraries): the data store is real */
bool n2kBusOk() { return true; }
uint32_t n2kMsgCount() { return 48213; }
/* ---------------- example data ---------------- */
static bool alarm_mode = false, twin_mode = false;

/* NMEA 2000 values go stale after 5 s, so they are sent again before every shot */
static void n2k_data() {
  auto put = [](uint32_t pgn, uint8_t src, N2kQty q, uint8_t inst, uint8_t sub, double v) {
    n2kSetPgnContext(pgn);
    n2kNoteSeen(pgn, src);
    n2kSet(q, inst, sub, v, src);
  };
  /* the Garmin plotter: position, speed over ground, volts */
  put(129025, 3, Q_LAT, 0, 0, 59.32931);
  put(129025, 3, Q_LON, 0, 0, 18.06858);
  put(129026, 3, Q_SOG, 0, 0, 5.9);
  put(129026, 3, Q_COG, 0, 0, 213);
  put(127508, 3, Q_BATT_V, 0, 0, 13.3);
  /* the transducer: depth, log, sea temperature */
  put(128267, 35, Q_DEPTH, 0, 0, alarm_mode ? 0.8 : 4.3);
  put(128267, 35, Q_DEPTH_OFFSET, 0, 0, 0.5);
  put(128259, 35, Q_STW, 0, 0, 5.6);
  put(130312, 35, Q_SEA_TEMP, 0, 0, 14.2);
  /* the engine gateway */
  put(127488, 64, Q_ENG_RPM, 0, 0, 1850);
  put(127489, 64, Q_ENG_COOL_T, 0, 0, alarm_mode ? 101 : 82);
  put(127489, 64, Q_ENG_OIL_P, 0, 0, 3.4);
  put(127489, 64, Q_ENG_OIL_T, 0, 0, 88);
  put(127489, 64, Q_ENG_ALT_V, 0, 0, 14.1);
  put(127489, 64, Q_ENG_FUEL_RATE, 0, 0, 6.8);
  put(127489, 64, Q_ENG_HOURS, 0, 0, 1234.5);
  put(127489, 64, Q_ENG_STATUS1, 0, 0, 0);
  put(127489, 64, Q_ENG_STATUS2, 0, 0, 0);
  if (twin_mode) {
    put(127488, 64, Q_ENG_RPM, 1, 0, 1820);
    put(127489, 64, Q_ENG_COOL_T, 1, 0, 84);
    put(127489, 64, Q_ENG_OIL_P, 1, 0, 3.2);
    put(127489, 64, Q_ENG_ALT_V, 1, 0, 14.0);
  }
  /* tanks */
  put(127505, 64, Q_TANK_LEVEL, 0, 1, 62);
  put(127505, 64, Q_TANK_CAP, 0, 1, 120);
  put(127505, 64, Q_TANK_LEVEL, 0, 2, 35);
  put(127505, 64, Q_TANK_LEVEL, 0, 5, alarm_mode ? 93 : 48);
  put(127505, 64, Q_TANK_LEVEL, 0, 0, 71);
  put(127505, 64, Q_TANK_CAP, 0, 0, 200);
}

static void example_data() {
  time_t now = time(nullptr);
  /* WiFi, place, weather */
  strcpy(g.ssid, "Marina");
  strcpy(g.wifi_status, "Connected to Marina\nIP 192.168.4.37");
  g.wifi_up = true; g.wifi_rssi = -63;
  strcpy(g.city, "Stockholm, Sweden"); strcpy(g.place, "Stockholm, Sweden");
  g.has_loc = true; g.utc_offset = 7200; g.offset_valid = true;
  strcpy(g.loc_status, "Location: Stockholm, Sweden");
  Weather &w = g.weather;
  w.valid = true; w.temp = 12.6f; w.feels = 10.9f; w.wind = alarm_mode ? 14.2f : 4.2f; w.humidity = 71; w.code = 2;
  w.today_max = 15; w.today_min = 7; w.fetched = now - 600;
  const char *days[] = { "Fri", "Sat", "Sun" };
  int codes[] = { 61, 3, 0 };
  for (int i = 0; i < 3; i++) { strcpy(w.fc_day[i], days[i]); w.fc_code[i] = codes[i]; w.fc_max[i] = 14 - i; w.fc_min[i] = 6 - i; }
  w.wind_dir = 225; w.today_code = 2; w.today_rain = 0; w.today_wind = 6; w.today_wdir = 225;
  w.sunrise_min = 8 * 60 + 50; w.sunset_min = 14 * 60 + 39;
  const float rain[] = { 3.4f, 0.3f, 0 }, wind[] = { 7, 5, 3 };
  const int wdir[] = { 200, 270, 315 };
  for (int i = 0; i < 3; i++) { w.fc_rain[i] = rain[i]; w.fc_wind[i] = wind[i]; w.fc_wdir[i] = wdir[i]; }
  g.weather_changed = true;
  /* Victron */
  struct { uint8_t type; const char *name; } dev[] = { { VIC_SOLAR, "SmartSolar 100/30" }, { VIC_BATTMON, "SmartShunt" },
                                                         { VIC_DCDC, "Orion XS" }, { VIC_ACCHG, "Blue Smart IP22" } };
  for (int i = 0; i < 4; i++) {
    vic_cfg[i].used = true; vic_cfg[i].type = dev[i].type; strcpy(vic_cfg[i].name, dev[i].name);
    snprintf(vic_cfg[i].mac, 18, "C0:11:22:33:44:%02X", i);
    VicData &d = vic_data[i];
    memset(&d, 0, sizeof(d));
    d.type = dev[i].type; d.last_seen = ms - 3000; d.key_ok = true; d.rssi = -60 - i * 4; d.remaining_min = -1;
    d.temp_c = NAN; d.aux_v = NAN; d.consumed_ah = NAN;
    d.batt_v = 13.32f; d.pv_w = NAN; d.yield_kwh = NAN; d.soc = NAN; d.in_v = NAN; d.out_v = NAN; d.ac_va = NAN;
  }
  vic_data[0].state = 3; vic_data[0].pv_w = 245; vic_data[0].yield_kwh = 1.23f; vic_data[0].batt_i = 17.6f;
  vic_data[1].soc = alarm_mode ? 18 : 87; vic_data[1].batt_i = alarm_mode ? -6.2f : 12.4f; vic_data[1].remaining_min = alarm_mode ? 214 : 1120;
  vic_data[1].batt_v = alarm_mode ? 12.41f : 13.32f;
  vic_data[2].state = 3; vic_data[2].in_v = 14.1f; vic_data[2].out_v = 13.5f; vic_data[2].batt_i = 4.1f;
  vic_data[3].state = 0; vic_data[3].batt_i = 0;
  /* RuuviTags */
  const char *names[] = { "Cabin", "Outside", "Fridge" };
  float now_t[] = { 19.4f, 6.3f, 4.1f };
  int lo[3][7] = { { 152, 149, 165, 170, 146, 151, 158 }, { -32, -18, 4, 12, -6, -41, 21 }, { 31, 29, 33, 30, 35, 32, 34 } };
  int hi[3][7] = { { 208, 211, 199, 204, 216, 209, 194 }, { 61, 85, 92, 110, 74, 38, 63 }, { 58, 61, 55, 64, 59, 66, 41 } };
  for (int i = 0; i < 3; i++) {
    RuuviCfg &c = ruuvi_cfg[i];
    c.used = true; snprintf(c.mac, 18, "E1:22:33:44:55:%02X", i); strcpy(c.name, names[i]);
    RuuviTag &t = tags[i];
    t.used = true; strcpy(t.addr, c.mac); t.temp = now_t[i]; t.has_temp = t.has_hum = t.has_pres = true;
    t.hum = 48 + i * 10; t.pres = 1012; t.batt_mv = 2950; t.rssi = -68 - i * 5; t.last_seen = ms - 4000;
    RuuviHist &h = ruuvi_hist[i];
    strcpy(h.mac, c.mac); h.day = (int32_t)((now + g.utc_offset) / 86400);
    for (int d = 0; d < 7; d++) { h.d[d].lo = lo[i][d]; h.d[d].hi = hi[i][d]; }
  }
  /* NMEA 2000: the devices on the bus */
  n2kDeviceUpdate(3, 229, 120, 25, "GPSMAP 922");
  n2kDeviceUpdate(35, 135, 130, 60, "DST810");
  n2kDeviceUpdate(64, 717, 140, 50, "YDEG-04");
  if (n2kTankCount() < 4) n2kTankFindOrAdd(0, 0);  // a diesel tank seen on the bus
  n2k_data();
  if (twin_mode) n2kSetTwin(true, nullptr, nullptr);
  /* history */
  HistBucket *hours, *daysb;
  history_get(&hours, &daysb);
  for (int i = 0; i < HIST_HOURS; i++) {
    int hr = (i + 20) % 24;  // ends at the current hour, roughly
    float sun = hr >= 6 && hr <= 20 ? 380 * sinf((hr - 6) / 14.0f * 3.14159f) : 0;
    hours[i] = { sun, 55 + 30 * (hr >= 7 && hr <= 22) + 40 * (hr == 8 || hr == 19), 70 + i * 0.7f };
  }
  float dsol[7] = { 1.9f, 2.4f, 0.8f, 1.2f, 2.8f, 2.1f, 1.23f }, dload[7] = { 1.4f, 1.6f, 1.3f, 1.5f, 1.7f, 1.2f, 0.9f };
  for (int i = 0; i < HIST_DAYS; i++) daysb[i] = { dsol[i] * 1000, dload[i] * 1000, 80 };
  HistSample *rec = (HistSample *)history_recent();
  for (int i = 0; i < HIST_RECENT; i++) rec[i] = { 200 + 45 * sinf(i / 6.0f) + (i % 7) * 4, 60 + (i % 9) * 3, 86 + i / 60.0f, 140 + 20 * sinf(i / 5.0f) };
  feat_ruuvi = true;
  feat_web = true;
  feat_sdlog = true;
  feat_csv = true;
  feat_battmode = true;
}

void format_local_time(char *tb, char *db) {
  time_t t = time(nullptr);
  struct tm tm;
  localtime_r(&t, &tm);
  strftime(tb, 16, "%H:%M", &tm);
  if (ui_translated)  // as ui_weather.cpp does on the board
    snprintf(db, 64, "%s %d %s %d", tr_weekday(tm.tm_wday), tm.tm_mday, tr_month(tm.tm_mon), tm.tm_year + 1900);
  else
    strftime(db, 64, "%A %d %B %Y", &tm);
}
void log_dump(String &out) { out = "21:00:01 esp32-S3-ws4-boat preview\n"; }
void sd_list_files(String &out) { out = "/boat.log\t186000\n/data.csv\t52000\n"; }
void yield() {}
void delayMicroseconds(unsigned) {}
RuuviHist ruuvi_hist[MAX_RUUVI];
fs::File fs::FS::open(const String &, const char *, bool) { return fs::File(); }
bool fs::File::isDirectory() { return false; }
IPAddress WiFiClass::localIP() { return IPAddress(); }
String IPAddress::toString() const { return String("127.0.0.1"); }
String n2kJson() { return String("{}"); }
bool n2kApplySetting(const String &, const String &) { return true; }
#include <chrono>
#include <thread>
int main(int argc, char **argv) {
  for (int i = 1; i < argc; i++) {
    if (!strcmp(argv[i], "alarm")) alarm_mode = true;
    else strlcpy(ui_lang, argv[i], LANG_CODE_LEN);  // e.g. "sv": the page in Swedish
  }
  state_init();
  lang_begin();
  history_begin();
  alarms_begin();
  n2kSettingsLoad();
  n2kLimitsInit();
  n2kDataInit();
  example_data();
  strcpy(g.web_name, "Boat");
  for (;;) {
    static unsigned long last = 0;
    ms = (unsigned long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    for (int i = 0; i < 4; i++) vic_data[i].last_seen = ms - 2000;
    for (int i = 0; i < 3; i++) tags[i].last_seen = ms - 2000;
    if (ms - last > 1000) { last = ms; n2k_data(); alarms_check(); }
    web_service();
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
}
/* the display's tank names (ui_n2k_common.cpp is LVGL code): the plain name, translated */
void uiTankName(const N2kTank *t, char *buf, size_t n, bool) { strlcpy(buf, t ? tr(t->name) : "", n); }
/* ble.cpp stand-ins */
uint32_t sensor_stale_ms(uint32_t base_ms) { return base_ms; }
void ble_scan_now() {}
