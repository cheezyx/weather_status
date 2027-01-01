A simple arduino project for displaying current weather temperature on small OLED screen.

- Arduino YUN
- 0.96" I2C OLED-screen 128x64, SSD1306

Wiring schematic below uses Arduino UNO and LCD 16x2 screen as a wiring reference.
The project itself uses an SSD1306 I2C OLED display.
Note: Arduino YUN has dedicated SDA and SCL pins. Connect to those instead of A4 and A5 pins.
<img width="1105" height="727" alt="image" src="https://github.com/user-attachments/assets/e3159c5a-7d0f-4446-83ef-e7c0b3d27171" />

Developed using Platformio extension on VSCode

Libraries:
- Bridge
- ArduinoJson
- SSD1306Ascii

Data:

- OpenMeteo (https://open-meteo.com)

