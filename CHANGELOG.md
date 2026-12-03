<!-- esp32-S3-ws4-boat v1.2.1 -->
# Changelog

The version is set by `FW_VERSION` in `app.h` and shown in Settings → Device → About,
on the web page and in the first log line at every start. Every file carries it on its
first line; `python3 tools/set_version.py <version>` changes it everywhere. Every change
gets an entry, newest first.

Versions are numbered **1.MINOR.PATCH**: fixes raise the last number (1.0.1, 1.0.2 ...),
new features raise the middle one and reset the last (1.1.0, 1.2.0 ...).

## 1.2.1 — 2026-12-03

- **"Log memory, CPU and battery" is kept over a restart** (Settings → Device → Debug). It was
  switched off again at every start, so the `BATT:` lines for testing battery mode could not
  include a restart. Switching it on or off is now logged.
- **Battery mode on a charger or after starting on the battery**: the board now also sees it is
  running on the LiPo when there is no computer on the USB port. A 12V USB charger gives no
  signal, and a board started with the power button had never seen external power go, so it
  kept showing "12V". The battery is now judged by the median of the last minute's readings
  (they jump by up to 80 mV), checked every 5 s instead of 10: below 4.12 V with the charger
  idle means nothing is charging it, so it runs the board (on USB the charger tops it up again
  at about 4.1 V, and its status line then says charging); a fall of more than 0.06 V within
  three minutes counts too. A computer leaving the USB port still switches at once.
- The battery percentage and the banner use the same median, so they no longer jump about.
- Going onto the battery no longer logs "WiFi: connection lost, reconnecting": WiFi is switched
  off on purpose then, and the log and the WiFi card now say so.
- Settings backup includes the switch.

## 1.2.0 — 2026-12-03

- **Weather tab without the clock**: the time and date are gone (the start page and the screen
  saver have them). In their place a 64 px weather symbol in its own colour, sun or moon by
  today's sunrise and sunset, with the description, high and low and feels-like beside it; a
  row with wind and its direction (N, NE ... in Swedish N, NO ...), humidity, and sunrise and
  sunset; and four day cards (today and three days ahead) with a 40 px symbol, high and low,
  rain in mm (blue when there is some) and the day's strongest wind.
- The weather request also asks Open-Meteo for the wind direction, each day's rain, strongest
  wind and its main direction. `/json` gains `code`, `is_day`, `wind_dir`, `sunrise`, `sunset`,
  and each forecast day `code`, `rain`, `wind`, `wind_dir`; the forecast now starts with today.
- **Web page**: the weather card shows the same symbols (drawn as small SVGs), the same row
  and the four day cards.
- **Power symbol** next to the WiFi signal in the start page header and under the SOC bar on the
  screen saver: a flash and "12V" (`EXT_POWER_TEXT` in `app.h`) on external power, a battery
  and its charge in orange while on the LiPo, red below 20 %.
- New `font_weather.c`: weather symbols in 24, 40 and 64 px from Font Awesome Free 6.7.2
  (`tools/gen_font_weather.py`).
- The start page header leaves out the year, and the weekday if space is short, to make room for
  the power symbol.
- The screenshot tool has a `lipo` mode: the start page and screen saver as on the battery.

## 1.1.0 — 2026-12-03

From Waveshare's V4.0 schematic (now in their repository), an ESPHome issue about the touch chip
and an ESPHome board file for V4 (see BOARD_NOTES.md, "From the V4.0 schematic").

- **The power button works**: a double press switches the board off (on battery the power is
  cut; on USB power the board sleeps until the button is pressed again), a single press wakes
  the screen. The button is read on GPIO16.
- **The charger tells the board when it charges**: the ETA6098's status line (CH32 EXIO0) is
  read and shown in Settings → Device → Power ("Charger: charging / not charging"). While it
  says "charging" the board is never taken to be on battery, and a change to "charging" ends
  battery mode. The battery line in the performance log shows it too, with the power button.
- **An empty battery now switches the board off** (SYS_EN released) instead of deep sleep,
  which still drew current; the power button starts it again.
- **"Probe card" can no longer switch off a battery-powered board**: it used to try every
  expander bit, SYS_EN (the battery power switch) among them, and both directions. SYS_EN
  now always stays on, and chip select is tried on EXIO4 first, where the schematic has it.
- **Touch chip check at start**: the GT911's configuration is read after reset; if it came up
  empty (which leaves the screen without touch), it is reset again with Waveshare's timing
  (200 ms reset, 300 ms wait), up to twice.
- The dimmest backlight steps stop at 247 (255 is fully off), as in the ESPHome V4 board file.
- Removed the SW6106 keep-alive: the V4.0 board has an ETA6098 charger and no SW6106.
- **README**: what's new in 1.1, a Power and battery section (battery mode, how the board knows it lost power, the power button, shutting down, the red LED), power notes from the V4.0 schematic and four new troubleshooting rows. Repeated paragraphs gathered into one Web page section.

## 1.0.2 — 2026-11-05

- Watchdog: the "battery monitor" step is split into its parts (the I2C read from the CH32
  chip, the USB check, writing the log line), so a restart message names the exact step.
  It restarted the board once with "stuck in 'battery monitor' for 30 s".
- An SD-card mount attempt (once a minute while the card is missing) no longer counts as a
  hang, and a log line that takes more than 2 s to reach the card is noted in /log.

## 1.0.1 — 2026-11-03

- **Unplugging USB-C goes straight onto the LiPo.** Battery mode used to start only after
  the cell voltage had fallen below 4.05 V twice (and never in the first two minutes), so
  with a full cell it could take a long time. It now starts at once when a computer's USB
  connection disappears, within about 20 s when a charger is pulled (the voltage drops
  clearly), and otherwise by the old rule. The cell is read every 10 s instead of 20 s.
  Power is back when a USB host appears or the voltage climbs clearly above the lowest it
  reached on the battery; a full cell reading 4.15 V no longer counts as "charging".
- **"Keep running on the battery" is on by default** (a board without a LiPo is not
  affected), so it survives a full reset.
- On the battery, Bluetooth scans every 6 minutes (the longest interval) instead of 5.
- The log says why the board went onto the battery and back.

## 1.0.0 — 2026-10-08 — first release

Brought in step with [esp32-S3-ws4-caravan](https://github.com/fredrikrudin/esp32-S3-ws4-caravan) 1.0:
the shared parts are now the same code, with the boat's NMEA 2000 screens on top.

New from the caravan display:

- Build: no more "'++' of a volatile is deprecated" warnings in the NMEA 2000 code
  (the counters are now written as `x = x + 1`).
- **Settings cards fold.** Each card starts folded, showing only its heading with an arrow
  on the right; a tap on the heading opens it (and scrolls it into view), another tap folds
  it again. A Settings page is now a short list of headings instead of several screens.
  (`sections_start_open` in `ui_common.cpp`; the screenshot tool shows them open.)
- **Scan finds networks again when the saved one is out of range.** While the board kept
  trying to join a network that wasn't there (reason 201, "network not found", over and
  over), the radio was never free and Scan found nothing; only a full reset helped. A scan
  now stops those attempts first, and then the remembered networks are tried again.
- **WiFi remembers up to 5 networks** (home and the caravan, say). Each network that
  connects is remembered with its password, most recent first. At start, and a minute after
  a failed attempt or a lost connection, the board scans and joins the strongest remembered
  network in range. Picking a remembered network in Settings fills in its password, and
  **Leave** removes it. The list is kept in flash ("wifis") and in the settings backup; a
  board with only one saved network starts its list with that one.
- **A mistyped Victron key now shows as "Wrong key"** instead of nonsense values. The
  advertisement only carries the key's first byte, so a key right at the start but wrong
  further on decrypted to random numbers (an AC charger showing 7324 W at 60 V and 120 A,
  state Unknown). Three nonsense records in a row now mark the device "Wrong key", and the
  log says to check its encryption key.
- **WiFi finds routers on channel 12 and 13.** The board was in WiFi's "world safe"
  mode, which searches channels 1-11 properly, so a network on 12 or 13 (allowed in
  Sweden and the rest of Europe) never showed up. The country is now set to Sweden
  (`WIFI_COUNTRY` in `app.h`), giving channels 1-13.
  A WiFi scan now logs each network with its channel and signal, and how many are hidden.
- **Power tab: a History button** top right, opening the same history screen as tapping a
  tile (solar and consumption per hour or per day).
- Tested with NimBLE-Arduino 2.5.2 (fixes for connections and remote reads); the README
  now names it.
- README: GFX Library for Arduino 1.6 or later is now strongly recommended, with the memory
  measured on the board (104 kB free after WiFi instead of 45 kB), and what to do if the
  picture shifts with the smaller bounce buffers.
- **Settings scroll without opening the keyboard.** The keyboard opened as soon as a finger
  landed on a text field, also when the finger went on to scroll the page. It now opens
  only on a tap.
- **On the LiPo, Bluetooth keeps reading the sensors**: one scan every 5 minutes (5 s long,
  with the radio to itself since WiFi is off) instead of switching Bluetooth off, so Victron
  and RuuviTag values stay current. With Settings open it still scans every 10 s.
- **Battery mode no longer looks switched off.** Going onto the LiPo dimmed the main screen
  to 10% directly, and nothing brought it back: touches went to the dark screen, so the
  board seemed dead until the screen saver happened to take over. It now shows the screen
  saver straight away (dim clock and the "Running on battery" banner); a tap brings the
  screen back at full brightness and it dims again after 30 s without touch.
- The Ruuvi tab on the display is called **Temp** (the full word doesn't fit beside the
  other tabs here; the mini, with fewer tabs, says Temperature), and with no tags added it
  says "No sensors added."
- **Language**: English (default) or Swedish, under Settings → Device → Language. Built in,
  as gettext `.po` files in `lang/` (edit with Poedit, `tools/i18n.py` builds them). Every
  screen is translated, the NMEA 2000 tabs, gauges, alarm texts, PGN names and the default
  engine and tank names included; Å, Ä and Ö show through `font_latin1.c`.
- **Ruuvi tab** (was Temp): each tag has a chart of its daily low and high over the last
  7 days, kept in flash.
- **Settings in four pages**: Connect, Sensors, NMEA 2000, Device.
- **Alarms** under Settings → Device: battery warning and alarm levels (were fixed at 20 %
  and 10 %), wind warning, SD card warning, and whether a new alarm wakes the screen. The
  start page banner now also shows Victron devices with a wrong key or gone quiet, inverter
  alarms, the battery running empty, strong wind, WiFi lost and the board's own battery, and
  the web page lists them at the top.
- **WiFi indicator** on the start page: the WiFi symbol with signal bars.
- **Debug** under Settings → Device: the **Serial monitor** switch (off by default: only
  faults go to USB serial) and the performance log. `N2K_DEBUG_SERIAL` output follows it.
- **Power**: optional battery mode on the onboard LiPo
  with a shutdown threshold; keep-alive for the SW6106 power bank chip where fitted.
- **Starting screen** with your own text, size, colour and time ("BOAT" by default).
- **Weather** every hour while the screen is awake (was every 15 minutes, always), and a
  **Refresh** button.
- **Web page**: can be switched off; sent in pieces (less memory); charts of the last
  24 hours and 10 minutes; board battery; warnings.
- The CPU is no longer slowed to 80 MHz under the screen saver or in battery mode, and
  the "Slow the CPU while the screen sleeps" switch is gone: the board froze (display and
  web page) soon after slowing down. The screen saver still dims the backlight.
- **The web server is new** (`web_http.cpp`), because the page loaded once and then
  stopped answering, and could freeze the display. Arduino's WebServer serves one
  connection at a time and waits on it: a browser's spare connection that sends nothing
  held it for 5 s, and a phone that went to sleep halfway through a reply for 10 s per
  piece. The new one handles six connections at once, only ever sends what the network
  takes without waiting, and drops connections that stall. When lwIP is short of memory
  for a moment it tries again instead of giving up (the first version did, and the page
  arrived cut off after 1436 bytes), and it lets the browser close the connection, so
  nothing still on its way is lost.
- **The web page is new**: one fixed file (`web_page.h`) that loads `/json` every 30 s and
  draws itself, so the board builds only a few kB of JSON per update instead of the whole
  page. It adapts to phone, tablet and PC, says when the board doesn't answer and keeps the
  last values, and pauses while the browser tab is hidden. `/json` has the charts' history
  and more fields; the old fields are unchanged. `tools/webpreview` runs it on a PC.
- Web page layout: cards fill the gaps in the grid instead of leaving holes, "Last 10
  minutes" takes the full width only with two or more charts.
- The web page follows the display's language (Settings → Device → Language): its texts
  come from the new `/lang` and the same `.po` files as the display (`tools/i18n.py` finds
  the page's `T("...")` texts), and `/json` sends the date, weather, Victron types and
  states and schedule days in it. The login, file list and log pages are translated too.
  Before, the page was English with a Swedish date and warnings.
- A watchdog: if the main loop (screen, web page and most services) stops for 30 s, the
  board restarts, and the first log lines after the restart say where it was stuck. A
  crash, brown-out or hardware watchdog reset is logged at start-up too.
- Renaming the web page (Settings → Connect → Web page) now also changes its address:
  "Cabby 620" is at `http://cabby-620.local/`, straight away and without a restart.
- The web page keeps working while the screen saver shows.
- WiFi modem sleep stays on. Turning it off while the web server ran (for faster `.local`
  answers) made the page load only now and then: WiFi and Bluetooth share the antenna, and
  without modem sleep Bluetooth cuts into WiFi traffic and packets are lost. Espressif calls
  modem sleep the essential prerequisite for running both.
- The web server keeps 12 kB of internal RAM free for WiFi: only ~35 kB is free with the
  display, WiFi and Bluetooth running, and replies sent at full speed could use the rest.
  It now sends two segments at a time, waits while memory is short, lets new connections
  wait while all six are busy (they got an error page before), and writes a line to the
  log once a minute when anything went wrong: stalled replies, send errors, or time spent
  waiting for memory or a free connection.
- `.local` keeps working for days: the board announces its name and address once a
  minute (with modem sleep it misses some of the questions, and phones and PCs keep an
  announcement for two minutes), starts mDNS again when WiFi comes back after a drop,
  and opens the web server's port again if it ever stops accepting connections. WiFi
  drops and reconnects are now in the log.
- Internal RAM no longer drains away: it fell from 32 kB to under 7 kB within an hour and
  the web page stopped. The Bluetooth scan ran without end, and NimBLE keeps every device
  still owing a scan response until a scan ends (phones change their address all the
  time, so in a busy place that list only grew). Low internal RAM is logged ("Memory:
  internal RAM low ..."), at most every 10 minutes, even without the performance log.
- **Update sensors** (Settings → Sensors) is now every 10 s to 6 minutes, 10 s by default
  (was continuously to every 10 s). Each scan listens for 3 s and starts with an empty
  list; between scans the radio is WiFi's alone. While Settings is open it scans every
  10 s so devices to add show up, and **Scan now** scans at once. Readings count as lost
  after three missed scans when that is longer than the usual limit, so a long interval
  doesn't show "No signal". An interval saved by an earlier build is not carried over.
- Every log line (`/log`, the card's `.log` file, USB serial) starts with the date and
  time, or the time since start ("+0:00:12") until the clock is set. The first lines after a
  restart showed UTC (the clock survives a restart, the local offset is loaded a moment
  later); they now show the time since start too.
- The web page updates every 30 s (was 5 s), and every 2 minutes once it has been left
  alone for 2 minutes: the sensors are read every 10 s at most, so faster updates only
  fetched the same numbers again, and each one is work for the board. **Update** (next to
  the status) updates at once and makes it quick again, as do switching something and
  coming back to the browser tab.
- The web page shows something at once: grey placeholder cards on the first visit, and on
  later visits the last values this browser saw, dimmed and marked with their time, until
  the board answers. The board sends the page compressed (8 kB instead of 22 kB), made by
  `tools/web_gz.py` from `web_page.h`; the build stops with a reminder if `web_page.h` has
  changed and the tool hasn't been run.
- The bottom of the web page is an **About** card, styled like the others but quieter:
  last update and the current update rate, the project, version, uptime and the log,
  files and JSON links, the source code, and the copyright and licence.
- Bluetooth scans are passive except while Settings is open. An active scan asks every
  device for its scan response, and NimBLE keeps each one in internal RAM until it answers
  or the scan ends: in a building full of phones, TVs and headphones that is many kB for
  every scan, and free internal RAM fell to 1 kB. RuuviTags and Victron devices send their
  data in the advertisement itself, so nothing is lost; names (needed only to pick
  devices in Settings) come with the active scans while Settings is open.
- On/off switches show their state at a glance, on the display and the web page: the
  chosen half is green for On and grey for Off (was the same blue for both).
- Fixed: the boat firmware did not compile ("overloaded function with no contextual type
  information" in `n2k_bus.cpp`: `logf` is also the C maths function).
- **About 58 kB more internal RAM with GFX Library for Arduino 1.6 or later.** The display's
  bounce buffers (internal RAM the picture is fed from) were the biggest single user of it:
  GFX 1.5.3 always takes 40 lines, 2 × 38.4 kB. With 1.6 the firmware chooses 10 lines
  (`BOUNCE_LINES` in `board.cpp`, 2 × 9.6 kB, as in Espressif's own example). It works
  with either version: with 1.5.3 nothing changes, and the boot log says which applies.
- The firmware is now compiled before release with the ESP32 core 3.3.11, NimBLE-Arduino
  2.5.1, NMEA2000, NMEA2000_esp32_twai, ArduinoJson 7.4.3, SensorLib 0.2.6, lvgl 8.4.0 and GFX Library 1.5.3 and 1.6.9.
- A "Memory:" line in the log every 10 minutes: free internal RAM, how it changed, and how
  much of that change happened during Bluetooth scans and battery connection attempts, to
  find what still uses up internal RAM over time.
- While the web server is receiving a request or sending a reply, the next Bluetooth scan
  waits (at most 20 s), so WiFi has the radio to itself during the transfer.
- With little internal RAM left, the web server now slows down (one segment at a time)
  instead of stopping, and only holds back below 6 kB.
- Tabs that are not on screen are no longer redrawn (Nav, Engine, Tanks too).
- History chart fixes (axis labels, totals that fit).
- Settings backup also holds the alarms, starting screen, power and debug settings and the
  language.
- Version 1.0 on the first line of every file, `tools/set_version.py`, CC BY-NC 4.0
  license (`LICENSE.md`), screenshots rendered by the real UI code (`tools/screenshots`).

Fixes to the first boat build:

- It did not compile: the start page used an undeclared variable for the depth, and the
  NMEA 2000 status text in Settings had line breaks inside a string.
- `n2k_bus_test.ino` was in the sketch folder as well as in `tools/`, so the Arduino IDE
  built it into the firmware (a second `setup()`). It is now only in `tools/n2k_bus_test/`.
- The gauge scales showed their numbers multiplied by 100 (oil pressure 0-600, coolant
  4000-12000): LVGL 8.4 gives the tick label buffer a length of 0.
- Full reset now also erases the NMEA 2000 settings and limits.
- The Engine tab's presets are stored in English and shown translated; "Babord" and
  "Styrbord" saved earlier are still recognised. The default engine name is "Engine"
  ("Motor" in Swedish).

## Before 1.0

### First build — 2026-09-28
- The boat display, derived from the caravan display: NMEA 2000 over the on-board CAN
  transceiver (start page, Nav, Engine and Tanks tabs, device browser, gauge ranges and
  limits, twin engines, web API), with Victron, RuuviTag, weather and SD card logging.
