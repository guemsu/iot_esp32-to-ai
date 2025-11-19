# ESP32 AHT20 Monitor

A simple ESP32 sketch that reads humidity and temperature from an AHT20 sensor using I2C on custom pins.

## Hardware Setup

### Connections
- **AHT20 SDA** → ESP32 **GPIO 21**
- **AHT20 SCL** → ESP32 **GPIO 22**
- **AHT20 VCC** → ESP32 **3.3V**
- **AHT20 GND** → ESP32 **GND**

### Tested Boards
- ESP32-DevKit-C (ESP32 Gen 1)
- ESP32-S3-DevKit (ESP32-S3)

## Features

- Reads humidity (%) and temperature (°C) from AHT20 sensor
- I2C on custom pins: SDA=21, SCL=22
- Serial output every 2 seconds (configurable via `POLL_MS`)
- Automatic retry if sensor initialization fails
- **Optional JSON output** (see commented code in `src/main.cpp`)

## Building and Uploading

### Prerequisites
- PlatformIO installed and configured
- ESP32 board connected via USB

### Build
```bash
cd c:\Users\rlaxo\Documents\PlatformIO\Projects\ble_test1
pio run -e esp32dev
```

### Upload
```bash
pio run -e esp32dev -t upload
```

### Monitor Serial Output
```bash
pio device monitor -e esp32dev
```

You should see output like:
```
ESP32 AHT20 monitor starting (SDA=21, SCL=22)
AHT20 initialized successfully.
AHT20 Humidity: 45.2 %	AHT20 Temperature: 22.5 C
AHT20 Humidity: 45.1 %	AHT20 Temperature: 22.5 C
...
```

## JSON Output (Optional)

To enable JSON format output instead of text, uncomment the JSON section in `src/main.cpp` (lines ~45-52):

```cpp
// Optional: Output as JSON format (uncomment to use)
Serial.print("{\"humidity\":");
Serial.print(humidity.relative_humidity, 1);
Serial.print(",\"temperature\":");
Serial.print(temp.temperature, 1);
Serial.println("}");
```

Output will then be:
```json
{"humidity":45.2,"temperature":22.5}
{"humidity":45.1,"temperature":22.5}
...
```

## Troubleshooting

### "Failed to find AHT20 sensor"
1. Check I2C connections (SDA=21, SCL=22)
2. Verify AHT20 power supply (3.3V)
3. Ensure pull-up resistors on SDA/SCL (typically 10kΩ)
4. Verify AHT20 I2C address (default 0x38)

### Serial Monitor shows nothing
1. Verify baud rate is **115200**
2. Check USB cable connection
3. Verify correct COM port selected in PlatformIO

## Library Dependencies

The project uses the following libraries (auto-installed via `platformio.ini`):
- **Adafruit AHTX0** - For AHT20 sensor communication
- **ESP32 Arduino Framework** - Core ESP32 support

## Configuration

To modify behavior, edit these constants in `src/main.cpp`:
- `SDA_PIN` - I2C SDA pin (default: 21)
- `SCL_PIN` - I2C SCL pin (default: 22)
- `POLL_MS` - Polling interval in milliseconds (default: 2000 = 2 seconds)

## License

Open source. Modify and use as needed.
