Some manauls about ESP32-2432S028

ESP32-2432S028 featurins Wi-Fi and Bluetooth connectivity along with a built-in 2.8-inch TFT display. 

Basic Info
MCU: ESP32 dual-core processor (240 MHz), with integrated Wi-Fi 802.11 b/g/n and Bluetooth 4.2 (BR/EDR + BLE).
Flash Memory: Typically 4 MB.
SRAM: 520 KB.
Power Supply: 5V input.
USB Interface: Micro-USB and TYPE-C

Display Info
Screen Type: TFT LCD
Screen Size: 2.8 inches
Resolution: 320 × 240 pixels (QVGA)
Color Depth: 65K/262K colors (RGB565 format commonly used)
Driver IC: ILI9341 (SPI interface)
Touch Panel: XPT2046 touch controller (SPI interface).

LVGL (Light and Versatile Graphics Library) an open-source enbadding GUI package.
LVGL itself does not directly control hardware, nor does it send “low-level commands” to the display controller to:

Manage GUI elements : such as buttons, text, progress bars, and charts.

Maintain the display frame buffer: rendering a full frame in memory.

Call user-provided driver callbacks: passing the pixel data from the buffer to the underlying

More information in ![LGVL](https://docs.lvgl.io/master/intro/getting_started/)
中文![LVGL](https://lvgl.100ask.net/master/index.html)
