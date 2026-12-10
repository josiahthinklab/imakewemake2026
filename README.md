# iMakeWeMake 2026: Arduino UNO R4 WiFi and ESP32 class files

This repository holds the class files for the 10th iMakeWeMake lecture on Wi-Fi with the Arduino UNO R4 WiFi and the ESP32 DevKit V1. It has the slides, the pin reference, every example sketch from the lecture, and the answers to the exercises.

Use it to follow the lecture, to try each example on your own boards, and to check your work after you try an exercise. Every sketch comes in two versions, one for each board, so you can compare them.

## What is inside

| File or folder | What it is |
|---|---|
| `IMWM_10th_06_Arduino_and_ESP32_WiFi.pdf` | The lecture slides. |
| `Pin_reference_Arduino_UNO_R4_WiFi_and_ESP32.pdf` | Which pin does what on both boards, plus the Arduino IDE setup steps. |
| `examples/uno-r4-wifi/` | The example sketches for the UNO R4 WiFi. |
| `examples/esp32-devkit/` | The example sketches for the ESP32 DevKit V1. |
| `exercises/uno-r4-wifi/` | The exercise answers for the UNO R4 WiFi. |
| `exercises/esp32-devkit/` | The exercise answers for the ESP32 DevKit V1. |

The number at the start of a name matches the lecture. For example, `08_esp32_websocket_led_server_station` is example 8 on the ESP32, and `ex05_r4_...` is the answer to Exercise 5 on the UNO R4 WiFi.

The end of a name tells you how the board uses Wi-Fi. `_station` joins your Wi-Fi or phone hotspot. `_access_point` makes its own Wi-Fi network.

## 1. Download the files

On this repository's GitHub page, click **Code**, then **Download ZIP**. Unzip it somewhere easy to find, such as your Documents folder.

Keep each `.ino` file inside its own folder. The Arduino IDE needs the folder and the file to have the same name.

## 2. Set up the Arduino IDE (once, with internet)

Follow the "Before class" page at the start of the pin reference PDF. In short:

1. In **Boards Manager**, install **Arduino UNO R4 Boards**.
2. In **File > Preferences > Additional boards manager URLs**, paste `https://espressif.github.io/arduino-esp32/package_esp32_index.json`. Then, in **Boards Manager**, install **esp32** by Espressif Systems.
3. In **Library Manager**, install **WebSockets** by Markus Sattler and **ArduinoJson** by Benoit Blanchon.

## 3. Run a sketch

1. Open the `.ino` file in the Arduino IDE.
2. Pick your board in **Tools > Board**:
   - UNO R4 WiFi: **Arduino UNO R4 Boards > Arduino UNO R4 WiFi**.
   - ESP32: **esp32 > DOIT ESP32 DEVKIT V1**.
3. Pick the board's port in **Tools > Port**. Not sure which one? Unplug the board and see which port disappears.
4. Click **Upload**.
5. Open **Tools > Serial Monitor** and set it to **115200 baud**. The board prints what it is doing there, including its IP address.

Start with `01_..._blink`. If the LED blinks, your board, cable and setup all work.

## 4. Change the Wi-Fi details first

Sketches that end in `_station` have these lines near the top. Change them before you upload:

```cpp
const char* ssid = "YourHotspot";       // your hotspot name (2.4 GHz)
const char* pass = "YourPassword";      // its password
const char* serverIP = "192.168.1.50";  // only in client sketches
```

- **ssid** and **pass**: your Wi-Fi or phone hotspot. Both boards only work on 2.4 GHz Wi-Fi.
- **serverIP**: only in client sketches. Put the IP address that the other board (the server) prints in its Serial Monitor.

Sketches that end in `_access_point` make their own network instead. The network name and password are in the sketch. Join that network with your phone or laptop.

## 5. Use the control pages

Some folders end in `_control_page`, such as `08_websocket_control_page`. Each holds a web page that controls a board from your browser.

1. Upload the matching sketch and note the IP address in the Serial Monitor.
2. Make sure your laptop or phone is on the same Wi-Fi as the board.
3. Open the `.html` file in your browser.
4. Type the board's IP address into the box and connect.

## About the exercise answers

Try each exercise on your own first, then compare with the answer. If your sketch works differently but does the job, that is fine.

## Good to know

- **UNO R4 WiFi pins** use 5 V. Its Qwiic port and ESP header are 3.3 V only.
- **ESP32 pins** use 3.3 V. GPIO 34, 35, 36 and 39 are input only.
- Read a potentiometer on the ESP32 with an ADC1 pin, such as GPIO 34. ADC2 pins don't work while Wi-Fi is on.
- On Windows, if the ESP32 won't upload, install the CH340 driver from `wch-ic.com/downloads/CH341SER_EXE.html`.
