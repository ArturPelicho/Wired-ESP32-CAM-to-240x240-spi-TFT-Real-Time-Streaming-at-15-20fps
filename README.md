# ESP32-CAM Real-Time TFT Video Stream
**High-Performance Camera Streaming System**

Stream live video from an ESP32-CAM directly to a round GC9A01 TFT display at 16-20 FPS with real-time performance metrics overlay.

Perfect for wireless camera systems, monitoring applications, FPV displays, or any project requiring compact real-time video streaming.

---

## 📋 Table of Contents
- [Acknowledgements](#acknowledgements)
- [Hardware Requirements](#hardware-requirements)
- [Features](#features)
- [Performance Metrics](#performance-metrics)
- [Complete Setup Guide](#complete-setup-guide)
- [Wiring Diagram](#wiring-diagram)
- [Software Installation](#software-installation)
- [Configuration](#configuration)
- [Uploading the Sketch](#uploading-the-sketch)
- [Usage](#usage)
- [Troubleshooting](#troubleshooting)
- [Customization](#customization)
- [Technical Details](#technical-details)

---

## 🙏 Acknowledgements

This project builds upon excellent open-source work from the community:

### Libraries & Frameworks
- **[TFT_eSPI](https://github.com/Bodmer/TFT_eSPI)** by Bodmer - Fast TFT display library with extensive driver support
- **[JPEGDEC](https://github.com/bitbank2/JPEGDEC)** by Larry Bank (BitBank) - High-performance JPEG decoder with zero-copy rendering
- **[ESP32 Camera Driver](https://github.com/espressif/esp32-camera)** by Espressif Systems - Native camera interface for ESP32

### Technical Resources
- ESP32-CAM pinout and camera configuration based on [AI-Thinker ESP32-CAM documentation](https://github.com/raphaelbs/esp32-cam-ai-thinker)
- GC9A01 display driver configuration adapted from TFT_eSPI examples
- JPEG decode callback pattern from JPEGDEC library examples

### Project Development
- **Engineering & Development**: Artur Jésero
- **Application**: General-purpose real-time video streaming
- **Testing Platform**: AI-Thinker ESP32-CAM with OV2640/OV3660 sensors

### Community Support
Thanks to the Arduino, ESP32, and maker communities for documentation, examples, and troubleshooting assistance.

---

## 🔧 Hardware Requirements

### Required Components

| Component | Specification | Notes |
|-----------|--------------|-------|
| **Microcontroller** | AI-Thinker ESP32-CAM | Includes OV2640 camera module |
| **Display** | 1.28" GC9A01 Round TFT | 240×240 pixels, SPI interface |
| **USB-UART Adapter** | FTDI or CP2102 | For programming the ESP32-CAM |
| **Power Supply** | 5V, 2A minimum | Stable power critical for camera operation |
| **Jumper Wires** | Male-to-Female | 7 wires minimum for connections |
| **Breadboard** | Optional | For prototyping |

### Camera Module Compatibility
- **Tested & Verified**: OV2640 (included with AI-Thinker ESP32-CAM) - 16-18 FPS
- **Tested & Verified**: OV3660 (drop-in replacement) - 18-20 FPS ⭐ Recommended
- **Resolution**: 240×240 optimized for GC9A01 display
- **Auto-detection**: Both sensors work without code changes

### Display Specifications
- **Type**: GC9A01 round TFT
- **Size**: 1.28 inches diagonal
- **Resolution**: 240×240 pixels
- **Interface**: SPI (4-wire + control pins)
- **Voltage**: 3.3V logic and power ⚠️ **Important**: Most GC9A01 displays are 3.3V only. Verify your specific module before applying 5V to avoid damage!

---

## ✨ Features

- ✅ **Real-time video streaming** at 16-18 FPS (OV2640) or 18-20 FPS (OV3660)
- ✅ **Flicker-free OSD overlay** with performance metrics displayed on a fixed black bar
- ✅ **Color-coded CPU monitoring**: Green (normal), Yellow (high), Red (critical)
- ✅ **Zero-copy JPEG decoding** for maximum efficiency
- ✅ **Double-buffered frame capture** for smooth streaming
- ✅ **Optimized camera sensor settings** for low latency
- ✅ **Circular display optimization** with geometry-aware text positioning
- ✅ **Protected OSD region** - video never overwrites metrics
- ✅ **Compact design** - Perfect for embedded applications, FPV displays, or monitoring systems

---

## 📊 Performance Metrics

| Metric | Value | Notes |
|--------|-------|-------|
| **Frame Rate (OV2640)** | 16-18 FPS | Tested & verified |
| **Frame Rate (OV3660)** | 18-20 FPS | Tested & verified ⭐ Recommended |
| **Resolution** | 240×240 | Perfect match for GC9A01 |
| **JPEG Quality** | 10 | Balanced for speed/quality (0-63 scale) |
| **Latency** | ~120-160ms | From capture to display |
| **CPU Usage** | 97-99% | High utilization (normal for real-time streaming) |
| **OSD Overhead** | <1% | Zero flicker, minimal impact on FPS |

---

## 🚀 Complete Setup Guide

### Step 1: Gather Your Hardware

Before starting, ensure you have:
- [ ] ESP32-CAM module (AI-Thinker)
- [ ] GC9A01 round TFT display (1.28")
- [ ] USB-UART adapter (FTDI, CP2102, or similar)
- [ ] 7× jumper wires (male-to-female)
- [ ] Micro-USB cable
- [ ] 5V 2A power supply
- [ ] Computer with Arduino IDE installed

### Step 2: Understand the Hardware

#### ESP32-CAM Pin Layout
The ESP32-CAM has limited available GPIO pins because most are used by the camera module.

**Pins RESERVED by Camera** (DO NOT USE):
- GPIO 0, 4, 5, 18, 19, 21, 22, 23, 25, 26, 27, 32, 34, 35, 36, 39

**Pins AVAILABLE for TFT**:
- GPIO 1, 2, 3, 12, 13, 14, 15, 16, 33

#### GC9A01 Display Pins
Your round TFT has 8 pins (may vary by manufacturer):

1. **BLK** - Backlight control (can connect to 3.3V for always-on)
2. **CS** - Chip Select (SPI)
3. **DC** - Data/Command select
4. **RES** - Reset
5. **SDA** - MOSI (SPI data out)
6. **SCL** - SPI Clock
7. **VCC** - Power (3.3V)
8. **GND** - Ground

---

## 🔌 Wiring Diagram

### Display to ESP32-CAM Connections

Connect the GC9A01 display to ESP32-CAM as follows:

| GC9A01 Pin | ESP32-CAM Pin | Wire Color Suggestion | Function |
|------------|---------------|----------------------|----------|
| VCC | 3.3V | Red | Power supply |
| GND | GND | Black | Ground |
| SCL | GPIO 13 | Yellow | SPI Clock |
| SDA | GPIO 15 | Blue | SPI Data (MOSI) |
| RES | GPIO 12 | Green | Reset |
| DC | GPIO 2 | Orange | Data/Command |
| CS | GPIO 14 | Purple | Chip Select |
| BLK | 3.3V | White (optional) | Backlight (always on) |

### USB-UART Adapter to ESP32-CAM (for programming only)

| UART Adapter | ESP32-CAM | Notes |
|--------------|-----------|-------|
| 5V | 5V | Power during programming |
| GND | GND | Common ground |
| TX | U0R | Data transmit |
| RX | U0T | Data receive |
| - | GPIO 0 → GND | Connect to enter flash mode |

**⚠️ IMPORTANT**: 
- Connect GPIO 0 to GND **only during upload**
- Disconnect GPIO 0 from GND after upload
- Power from UART adapter is sufficient for programming
- Use 5V 2A supply for normal operation with camera active

---

## 💻 Software Installation

### Install Arduino IDE

1. Download Arduino IDE from [arduino.cc/downloads](https://www.arduino.cc/en/software)
2. Install version **1.8.19** or **2.x** (both work)
3. Launch Arduino IDE

### Add ESP32 Board Support

1. Open **File → Preferences**
2. In "Additional Board Manager URLs", add:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Click **OK**
4. Open **Tools → Board → Boards Manager**
5. Search for **"esp32"**
6. Install **"ESP32 by Espressif Systems"** (version 2.0.x or newer)
7. Wait for installation to complete

### Install Required Libraries

#### Method 1: Arduino Library Manager (Recommended)

1. Open **Sketch → Include Library → Manage Libraries**
2. Search for **"TFT_eSPI"**
   - Install **TFT_eSPI by Bodmer** (latest version)
3. Search for **"JPEGDEC"**
   - Install **JPEGDEC by BitBank** (latest version)
4. Close Library Manager

#### Method 2: Manual Installation

If Library Manager fails:

1. Download libraries from GitHub:
   - [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI/archive/refs/heads/master.zip)
   - [JPEGDEC](https://github.com/bitbank2/JPEGDEC/archive/refs/heads/master.zip)

2. Extract both ZIP files

3. Copy folders to Arduino libraries:
   - **Windows**: `C:\Users\[YourName]\Documents\Arduino\libraries\`
   - **Mac**: `~/Documents/Arduino/libraries/`
   - **Linux**: `~/Arduino/libraries/`

4. Restart Arduino IDE

---

## ⚙️ Configuration

### Configure TFT_eSPI for GC9A01

**This is the MOST IMPORTANT step!** TFT_eSPI needs to know your display type and wiring.

#### Find User_Setup.h

**Windows**:
```
C:\Users\[YourName]\Documents\Arduino\libraries\TFT_eSPI\User_Setup.h
```

**Mac**:
```
~/Documents/Arduino/libraries/TFT_eSPI/User_Setup.h
```

**Linux**:
```
~/Arduino/libraries/TFT_eSPI/User_Setup.h
```

#### Edit User_Setup.h

Open the file in a text editor (Notepad++, VS Code, or Arduino IDE).

**Step 1: Select GC9A01 Driver (around line 65)**

Find this section:
```cpp
// Only define one driver, the other ones must be commented out
#define ILI9341_DRIVER
//#define ST7735_DRIVER
//#define GC9A01_DRIVER
```

Change to:
```cpp
// Only define one driver, the other ones must be commented out
//#define ILI9341_DRIVER       // ← Comment out this line
//#define ST7735_DRIVER
#define GC9A01_DRIVER         // ← Uncomment this line
```

**Step 2: Set Display Resolution (around line 95)**

Find:
```cpp
// For ST7789, ST7735, ILI9163 and GC9A01 ONLY, define the pixel width and height in portrait orientation
```

Add these lines:
```cpp
#define TFT_WIDTH  240
#define TFT_HEIGHT 240
```

**Step 3: Configure Pin Connections (around line 220)**

Find the ESP32 section:
```cpp
// For ESP32 Dev board (only tested with ILI9341 display)
```

Replace the pin definitions with:
```cpp
// ESP32-CAM + GC9A01 Configuration
#define TFT_MOSI 15  // SDA pin on display
#define TFT_SCLK 13  // SCL pin on display
#define TFT_CS   14  // CS pin on display
#define TFT_DC    2  // DC pin on display
#define TFT_RST  12  // RES pin on display
#define TFT_BL   -1  // BLK (backlight - set to -1 if always on)
```

**Step 4: Save the File**

Save `User_Setup.h` and close the editor.

---

## 📤 Uploading the Sketch

### Prepare the Code

1. Download this project to your computer
2. Navigate to the folder: `ESP32_CAM_TFT_Stream/`
3. Open `ESP32_CAM_TFT_Stream.ino` in Arduino IDE

### Configure Arduino IDE

1. **Select Board**: **Tools → Board → ESP32 Arduino → AI Thinker ESP32-CAM**
2. **Set Upload Speed**: **Tools → Upload Speed → 115200**
3. **Select Port**: **Tools → Port → [Your UART Adapter Port]**
   - Windows: `COM3`, `COM4`, etc.
   - Mac/Linux: `/dev/ttyUSB0`, `/dev/cu.usbserial`, etc.

### Enter Flash Mode

**Before uploading:**

1. Connect **GPIO 0** to **GND** on ESP32-CAM (use a jumper wire)
2. Press the **RESET** button on ESP32-CAM (or power cycle)
3. ESP32-CAM is now in flash mode

### Upload

1. Click **Upload** button (→) in Arduino IDE
2. Wait for compilation (may take 1-2 minutes first time)
3. Watch for upload progress:
   ```
   Connecting........___
   Chip is ESP32-D0WDQ6 (revision 1)
   Writing at 0x00010000... (100%)
   ```
4. When you see **"Hard resetting via RTS pin..."**, upload is complete

### Exit Flash Mode

1. **Disconnect GPIO 0 from GND**
2. Press **RESET** button on ESP32-CAM
3. The sketch will now run

---

## 📺 Usage

### Power Up Sequence

1. **Connect display** to ESP32-CAM (if not already connected)
2. **Power ESP32-CAM** with 5V 2A supply (not UART adapter)
3. Watch the display for startup sequence:

   **Step 1**: Black screen (1 second) - Initializing  
   **Step 2**: "Initializing Camera..." text appears  
   **Step 3**: Green screen with "Ready!" (1 second)  
   **Step 4**: Live camera feed starts  
   **Step 5**: Black bar at bottom shows metrics  

### On-Screen Display (OSD)

At the bottom of the circular display, you'll see:

```
FPS:14    CPU:82%
```

- **FPS**: Current frames per second (updates every second)
- **CPU**: Processor usage percentage
  - 🟢 **Green** (0-75%): Normal operation
  - 🟡 **Yellow** (75-90%): High load
  - 🔴 **Red** (90-100%): Critical load

### Serial Monitor (Optional)

For debugging, open **Tools → Serial Monitor** at **115200 baud**:

```
ESP32-CAM to TFT Stream Starting...
Camera initialized successfully
Starting stream...
FPS: 14.2 | CPU: 81.3%
FPS: 13.8 | CPU: 83.1%
```

---

## 🔧 Troubleshooting

### "Camera init failed: 0x..."

**Causes**:
- Camera ribbon cable not properly connected
- Insufficient power supply (camera needs stable 5V 2A)
- Faulty camera module

**Solutions**:
1. Check camera ribbon cable - ensure it's fully inserted and locked
2. Use a quality 5V 2A power supply (not USB from computer)
3. Try a different ESP32-CAM module

### Display Shows Nothing / White Screen

**Causes**:
- Incorrect wiring
- Wrong driver in User_Setup.h
- TFT not powered

**Solutions**:
1. Verify all 7 wires are connected correctly (see wiring table)
2. Check User_Setup.h has `#define GC9A01_DRIVER` uncommented
3. Measure voltage: GC9A01 VCC should show 3.3V
4. Try different `tft.setRotation()` values (0, 1, 2, or 3) in code

### Low FPS (<10)

**Causes**:
- Power supply insufficient
- Poor quality camera module
- Interference on SPI bus

**Solutions**:
1. Use dedicated 5V 2A supply (not UART adapter power)
2. Keep wires short (<15cm)
3. Try reducing JPEG quality: change `config.jpeg_quality = 10;` to `12` or `15`

### Upload Fails / "Failed to connect"

**Causes**:
- GPIO 0 not connected to GND during upload
- Wrong COM port selected
- UART adapter drivers not installed

**Solutions**:
1. **Critical**: Connect GPIO 0 to GND before powering on
2. Press RESET button after connecting GPIO 0 to GND
3. Install CH340/CP2102 drivers for your UART adapter
4. Try different USB cable
5. Reduce upload speed: **Tools → Upload Speed → 115200**

### OSD Flickering

**Fixed in this version!** If you experience flickering:
- Ensure you're using the latest code version
- OSD is now drawn on a protected black bar at bottom
- Video rendering stops at Y=210 to preserve OSD region

### ESP32-CAM Crashes/Reboots

**Causes**:
- Brownout (voltage drop when camera activates)
- Insufficient power capacity

**Solutions**:
1. Use high-quality 5V 2A power supply
2. Add 1000µF capacitor between 5V and GND near ESP32-CAM
3. Check Serial Monitor for brownout messages

---

## 🎨 Customization

### Change OSD Position

Edit these defines in the code:

```cpp
#define OSD_BAR_HEIGHT 30        // Height of black bar
#define OSD_TEXT_X_CENTER 120    // Horizontal center
#define OSD_TEXT_SPACING 50      // Space between FPS and CPU
```

### Adjust Camera Settings

In `setup()`, modify sensor parameters:

```cpp
sensor_t * s = esp_camera_sensor_get();
s->set_brightness(s, 0);     // -2 to 2
s->set_contrast(s, 0);       // -2 to 2
s->set_saturation(s, 0);     // -2 to 2
s->set_hmirror(s, 0);        // 0 = normal, 1 = mirror
s->set_vflip(s, 0);          // 0 = normal, 1 = flip
```

### Change JPEG Quality

Lower number = better quality, lower FPS. Higher number = worse quality, higher FPS.

```cpp
config.jpeg_quality = 10;  // Range: 0 (best) to 63 (worst)
```

Try values: 8 (high quality), 10 (balanced), 12-15 (speed priority)

### Display Rotation

Change display orientation:

```cpp
tft.setRotation(0);  // 0, 1, 2, or 3 (90° increments)
```

### Upgrade to OV3660 ⭐ Recommended

The OV3660 camera module offers significantly better performance. **Tested and verified upgrade:**

1. **Hardware**: Replace OV2640 with OV3660 module (same pinout, drop-in replacement)
2. **Code**: No changes needed! ESP32 camera driver auto-detects sensor type
3. **Verified Performance**: 
   - OV2640: 16-18 FPS
   - OV3660: **18-20 FPS** (+2-4 FPS improvement)
   - Better image quality in low light
   - Higher maximum resolution available (2048×1536 vs 1600×1200)

---

## 🔬 Technical Details

### System Architecture

```
[OV2640 Camera] → [ESP32 JPEG Encoder] → [PSRAM Buffer]
                         ↓
              [JPEGDEC Library Decoder]
                         ↓
            [TFT_eSPI Direct Rendering] → [GC9A01 Display]
                         ↓
              [Fixed OSD Bar at Y=210]
```

### Memory Management

- **Frame buffer**: 2× buffers (double buffering via `fb_count = 2`)
- **JPEG decode**: Zero-copy via callback (`JPEGDraw()`)
- **OSD rendering**: Direct drawing on protected screen region
- **PSRAM**: Used automatically by ESP32-CAM for frame buffers

### Performance Optimization Techniques

1. **Zero-copy rendering**: JPEG blocks drawn directly to TFT (no intermediate buffer)
2. **Frame clipping**: Video stops at Y=210, OSD region never overwritten
3. **Integer-only OSD updates**: Text redraws only when rounded values change
4. **Latest frame grabbing**: `CAMERA_GRAB_LATEST` discards old frames
5. **Optimized JPEG quality**: Balance between size and decode time

### Circular Display Geometry

For a 240×240 circular display:
- **Center**: (120, 120)
- **Radius**: 120 pixels
- **Visible width at Y=218**: ~130 pixels (X=55 to X=185)
- **OSD positioning**: Centered at X=120 for maximum visibility

---

## 📄 License

This project uses the following open-source libraries:

- **TFT_eSPI**: [FreeBSD License](https://github.com/Bodmer/TFT_eSPI/blob/master/license.txt)
- **JPEGDEC**: [Apache License 2.0](https://github.com/bitbank2/JPEGDEC/blob/master/LICENSE)
- **ESP32 Arduino Core**: [LGPL 2.1](https://github.com/espressif/arduino-esp32/blob/master/LICENSE.md)

This project code is provided as-is for educational and personal use.

---

## 🤝 Contributing

Found a bug? Have an improvement? Contributions welcome!

1. Test thoroughly with your hardware setup
2. Document changes clearly
3. Follow existing code style
4. Update relevant documentation

---

## 📞 Support

For hardware-specific issues:
- **ESP32-CAM**: [Espressif Forums](https://www.esp32.com/)
- **TFT_eSPI**: [GitHub Issues](https://github.com/Bodmer/TFT_eSPI/issues)
- **JPEGDEC**: [GitHub Issues](https://github.com/bitbank2/JPEGDEC/issues)

---

**Project**: ESP32-CAM Real-Time TFT Video Stream  
**Engineering**: Artur Jésero
**Last Updated**: November 2025  
**Version**: 2.0

---

*Built with ❤️ using open-source tools and community support*
