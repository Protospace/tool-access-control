# Protospace Tool Access Control

RFID-based tool lockout built for Calgary Protospace. Each shop tool
(lathe, mill, CNC, wood shops) gets a small ESP8266 controller that 
powers a relay controlling the tool's contactor. Members swipe their RFID 
membership card; the controller checks the tag against a central list and
energizes the tool until it is switched off.

## Repository layout

```
board_firmware/      ESP8266 firmware (PlatformIO / Arduino)
addon_board_design/  Add-on board, Eagle project (v2): boot switch +
                     screw terminals for button, LEDs, RFID reader
                     - relaybrd addon-v2.sch  schematic
                     - relaybrd addon-v2.brd  PCB
```

## Hardware

- Control board: ESP8266 relay controller, see the
  [esp-12f-relay-x1 device page](https://devices.esphome.io/devices/esp-12f-relay-x1/)
- Relay output (contactor coil) on GPIO5
- Serial RFID reader @ 9600 baud (GPIO2 RX / GPIO0 TX)
- Two buttons:
  - "OFF" (GPIO13) — turns the relay off
  - "RST" (GPIO12)
- LEDs: red (GPIO15) = WiFi/broker status, green (GPIO16) = relay on
- Free IO: GPIO14

Pin map lives in `board_firmware/include/definitions.h`.

The relay is meant to drive a **contactor coil**, not the tool's load
directly: the contactor carries the main current while the relay only
switches the coil. Do not switch high-current loads directly through the
relay.

## Firmware

Built with PlatformIO (`board_firmware/`), Arduino framework. Dependencies
(see `platformio.ini`): PubSubClient, ArduinoJson, WiFiManager.

```sh
pio run          # build
pio run -t upload # flash (upload_port set to COM4 in platformio.ini)
```

Secrets are kept out of git via `.gitignore` (`certs`, `secrets.h`,
`secrets.txt`). What each one contains:

- `include/secrets.h` — compile-time defaults baked into the firmware:
  MQTT broker hostname, web-server base URL and port, the HTTP auth token
  used to download the tag cache, and the CA certificate / fingerprint of
  the broker's TLS certificate.
- `secrets.txt` — deployment notes: the `mosquitto_passwd` commands used to
  create the per-device MQTT credentials on the broker (one username/password
  pair per lockout device).
- `certs/` — the CA and server key/certificate material (keys, CSRs,
  `openssl.conf`, fingerprint) used to build the broker's TLS certificates.
  `new_cert/` holds the re-issued set and `backup/` an archived copy.

### Activation (first-time setup)

1. Power up the device.
2. Connect to the `PS-blank` WiFi network.
3. Open <http://192.168.4.1> in the browser.
4. Enter the WiFi information (SSID, password).
5. Enter the device's MQTT credentials. These must be created beforehand on
   the MQTT broker — one set of credentials per device is required.
6. Choose the tool type for the device (`common`, `lathe`, `mill`, `wood`,
   `wood2`, `cnc`).
7. Click save. The device reboots and starts working with card scans.

The broker address and web-server URL fields in the portal are pre-filled
with the compile-time defaults from `secrets.h`.

### Factory reset

1. Power down the device.
2. Press the lockout button.
3. Power up the device.
4. Keep the button pressed for 10 seconds. It reboots with default settings.

### MQTT protocol

Broker on port 1883. All topics are prefixed with the device name
(`<name>` = sensorname):

| Direction | Topic                | Payload                            | Meaning                          |
|-----------|----------------------|------------------------------------|----------------------------------|
| out       | `<name>/connect_out` | `name,VERSION,type`                | announce on connect              |
| out       | `<name>/rfid_out`    | `{"rfid_tag": "...", "type": ...}` | card presented                   |
| out       | `<name>/relay_out`   | `{"relay": 0}`                     | member pressed OFF               |
| out       | `<name>/pong_out`    | `{"pong": n}`                      | reply to ping                    |
| in        | `<name>/relay_in`    | `{"relay": 0\|1}`                  | authorize / release              |
| in        | `<name>/ping_in`     | `{"ping": n}`                      | keepalive                        |
| in        | `<name>/reboot_in`   | (any)                              | reboot device                    |
| in        | `<name>/update_in`   | `{"update": "<file>"}`             | OTA: fetch `/firmware/<file>`    |

### Offline operation (tag cache)

On every broker (re)connect the device downloads the allowed-tag list for
its tool type from `http://<url>:1880/<type>_json` (auth header from
`secrets`) and caches it to flash. If the broker is down, or WiFi is 
unavailable, cards are checked against the cache locally — valid tag 
closes the relay directly, invalid tag fast-blinks the red LED.

The cache is stored with **flash wear leveling**: instead of overwriting a
single sector, each save is written to one of 8 rotating raw flash sectors
(`CACHE_ROTATES` in `include/flash.h`). Every copy is CRC32-checked and
timestamped, and at boot the firmware scans all slots and keeps the newest
valid one — so a power loss mid-write just loses one slot. The rotation
spreads the erase/write cycles across the sectors instead of wearing out
one spot.

### Misc behavior

- **LEDs**: red blinking = WiFi/broker not connected, red solid = broker
  connected; green solid = relay energized.
- **Daily restart**: if nobody has logged on within 24 h the device reboots.
- **OTA**: `update_in` triggers an HTTP firmware fetch and reboot; the
  update file is served at `<url>:1880/firmware/`.

## Backend

The backend runs **Node-RED**. It manages the allowed-tag list per tool
type, triggers OTA firmware updates, and provides logging.

## Add-on board

`addon_board_design/` contains the add-on board (Eagle `.sch` / `.brd`).
It provides one boot switch (for flashing) and screw terminals for the
lockout button, LEDs, and RFID reader.

## License

See [`License`](License).
