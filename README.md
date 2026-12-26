# mqtt_S3Slave

MQTT & ESP-NOW slave for gas balloon sensor data (M5StampS3).

- Receives ESP-NOW packets from the balloon master and stores the readings in global variables.
- Connects to WiFi (static IP) and publishes the readings as JSON to the MQTT broker (topic `balloon/readings`) every 5 seconds.

No web monitoring / control interface.

Connection to the MQTT Server over LAN (BWI_MicroTik) & Starlink

---

## Data flow

```
Balloon master (ESP-NOW sender)
        |  ESP-NOW radio (no WiFi/IP needed)
        v
espnow.cpp : OnDataRecv()   -->  fills global variables
        v
mqtt.cpp : generateJsonData()  -->  mqttClient.publish()
        |
        v
MQTT broker  (topic: balloon/readings)
```

- **Reception:** `esp_now_register_recv_cb(OnDataRecv)` in `espnow.cpp`. The callback decodes the incoming packet (`struct_message`) and updates the global measurement variables.
- **Forwarding:** `mqttLoop()` in `mqtt.cpp` reads the globals every 5 s, builds a JSON payload and publishes it via MQTT.
- **Note:** MQTT is **publish-only** (no `subscribe()`). The only data input is ESP-NOW — not Serial, not MQTT.

## Modules

| File | Purpose |
|---|---|
| `src/m5S3_mqtt-slave.cpp` | Main sketch: `setup()` (init ESP-NOW + MQTT), `loop()` (`mqttLoop()`) |
| `src/espnow.cpp` | ESP-NOW reception (`OnDataRecv`), fills the measurement globals |
| `src/mqtt.cpp` | WiFi connection, MQTT client, JSON generation, publishing |
| `include/espnow.h` | `extern` declarations of the measurement globals |
| `include/mqtt.h` | Declarations of `init_mqtt()` / `mqttLoop()` |
| `platformio.ini` | PlatformIO build configuration |

## Transferred measurements

The ESP-NOW packet (`struct_message` in `espnow.cpp`) carries, among others:

- **Baro / Kalman:** altitude (`alt`), climb rate (`vario`), acceleration (`a_baro`)
- **GPS:** date/time, latitude/longitude, altitude, ground speed, track angle
- **Ruuvi:** outside temperature (`ruuvi_Temp`), humidity (`ruuvi_Hum`)
- **Status:** `runtime`, `readingId`, `pushBurn`, `actSlaves`

Published JSON (topic `balloon/readings`): `runtime`, `gpsDateTime`, `Lat_deg`, `Lon_deg`, `HDG_deg`, `GS_kt`, `GPS_Alt_m`, `Baro_Alt_m`, `KalF_vSpeed`, `KalF_Acc`, `Atm_Temp`, `Atm_Hum`.

## Configuration (in `src/mqtt.cpp`)

- **WiFi:** SSID `BWI_MicroTik`, static IP `192.168.88.52` (gateway `192.168.88.1`)
- **MQTT:** broker `bmq.gimmbh.com:1883`, user `lorMQTT`, client ID `M5Stack_Balloon`, topic `balloon/readings`, publish interval `5000 ms`

## Build & flash (PlatformIO)

```bash
pio run -e esp32-s3-devkitc-1                    # compile
pio run -e esp32-s3-devkitc-1-Linux -t upload    # flash (/dev/ttyACM0)
pio device monitor -b 115200                     # serial monitor (debug output only)
```

## Notes

- **Serial = output only** (debug/log). No data is received over the serial connection.
- MQTT and WiFi credentials are stored in plaintext in `src/mqtt.cpp`.
- `mqttReconnect()` blocks with a 5 s retry until connected; ESP-NOW reception keeps running in a separate task.