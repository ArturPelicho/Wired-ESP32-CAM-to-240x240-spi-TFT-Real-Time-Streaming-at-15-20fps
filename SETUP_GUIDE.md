# 🔧 Setup Guide: TFT_eSPI Configuration for GC9A01

## ❓ Why Do I Need to Edit User_Setup.h?

### The Short Answer
The `#include` statements tell the compiler **which libraries to use**.  
The `User_Setup.h` file tells those libraries **how your hardware is wired**.

Think of it like this:
- `#include <TFT_eSPI.h>` = "Use the TFT display library" ✅ Done in your sketch
- `User_Setup.h` = "Here's how my specific display is connected" ⚠️ You must configure this

---

## 📍 Step 1: Find User_Setup.h

After installing TFT_eSPI via Arduino IDE Library Manager, find this file:

**Windows:**
```
C:\Users\<YourUsername>\Documents\Arduino\libraries\TFT_eSPI\User_Setup.h
```

> **Note:** Replace `<YourUsername>` with your actual Windows username.

**To find it in Arduino IDE:**
1. File → Preferences
2. Note your "Sketchbook location" (usually `Documents\Arduino`)
3. Navigate to that folder → `libraries\TFT_eSPI\User_Setup.h`
4. Open with Notepad++ or VS Code

---

## 🔧 Step 2: Edit User_Setup.h

### A. Select GC9A01 Driver (Around Line 63)

**Find this section:**
```cpp
// Only define one driver, the other ones must be commented out
#define ILI9341_DRIVER       // Generic driver for common displays
//#define ST7735_DRIVER
//#define GC9A01_DRIVER
```

**Change it to:**
```cpp
// Only define one driver, the other ones must be commented out
//#define ILI9341_DRIVER       // Generic driver for common displays (COMMENTED OUT)
//#define ST7735_DRIVER
#define GC9A01_DRIVER         // ← UNCOMMENT THIS LINE
```

---

### B. Set Display Resolution (Around Line 95)

**Find this section:**
```cpp
// For ST7789, ST7735, ILI9163 and GC9A01 ONLY, define the pixel width and height
// #define TFT_WIDTH  80
// #define TFT_WIDTH  128
// #define TFT_WIDTH  240
// #define TFT_HEIGHT 160
// #define TFT_HEIGHT 240
// #define TFT_HEIGHT 320
```

**Add these lines (uncommented):**
```cpp
#define TFT_WIDTH  240   // ← ADD THIS
#define TFT_HEIGHT 240   // ← ADD THIS (GC9A01 is 240×240)
```

---

### C. Configure ESP32-CAM Pin Connections (Around Line 217)

**Find this section:**
```cpp
// For ESP32 Dev board (only tested with GC9A01 display)
// The hardware SPI can be mapped to any pins

//#define TFT_MOSI 15
//#define TFT_SCLK 14
//#define TFT_CS   5
//#define TFT_DC   27
//#define TFT_RST  33
//#define TFT_BL   22
```

**Uncomment and adjust to YOUR wiring:**

#### Option 1: If you use standard GC9A01 wiring (recommended)
```cpp
#define TFT_MOSI 15  // ← Remove the // at start
#define TFT_SCLK 14
#define TFT_CS    5
#define TFT_DC   27
#define TFT_RST  33
//#define TFT_BL  22  // Optional: backlight control
```

#### Option 2: If you have different wiring
Replace the pin numbers with YOUR actual connections:
```cpp
#define TFT_MOSI 13  // Your MOSI pin (might be labeled SDA on display)
#define TFT_SCLK 12  // Your SCK pin (might be labeled SCL on display)
#define TFT_CS   15  // Your CS pin (Chip Select)
#define TFT_DC    2  // Your DC pin (Data/Command)
#define TFT_RST   4  // Your RST pin (Reset)
```

⚠️ **IMPORTANT:** Make sure these pins don't conflict with ESP32-CAM's camera pins!

---

## 🔌 Typical ESP32-CAM to GC9A01 Wiring

| GC9A01 Pin | ESP32-CAM GPIO | Note |
|------------|----------------|------|
| VCC        | 3.3V           | Power (NOT 5V!) |
| GND        | GND            | Ground |
| SCL (SCK)  | GPIO 14        | SPI Clock |
| SDA (MOSI) | GPIO 15        | SPI Data Out |
| RES (RST)  | GPIO 33        | Reset |
| DC         | GPIO 27        | Data/Command |
| CS         | GPIO 5         | Chip Select |
| BL         | 3.3V or GPIO 22| Backlight (can wire to 3.3V directly) |

⚠️ **Avoid these ESP32-CAM pins** (used by camera):
- GPIO 0, 2, 4, 5, 18, 19, 21, 22, 23, 25, 26, 27, 32, 34-39

Recommended free pins: 12, 13, 14, 15, 33

---

## 💾 Step 3: Save and Close

1. Save `User_Setup.h`
2. Close and reopen Arduino IDE (to reload the library configuration)
3. Open your `ESP32_CAM_TFT_Stream.ino` sketch
4. Upload!

---

## ✅ Verification

After upload, your display should show:
1. "Initializing Camera..." (white text)
2. "Ready!" (green screen)
3. Live camera feed with FPS/CPU overlay in top-left

---

## 🐛 Troubleshooting

### Display is blank
- Check power (3.3V, NOT 5V)
- Verify wiring matches `User_Setup.h`
- Try different `tft.setRotation(0-3)` values in sketch

### Display shows garbage/wrong colors
- Wrong driver selected (make sure `GC9A01_DRIVER` is uncommented)
- Try adding: `#define TFT_INVERSION_ON` in User_Setup.h

### Compile errors about pins
- Pin numbers in User_Setup.h might conflict with camera
- Use pins NOT listed in camera pin definitions

### "Library not found"
- Reinstall via Library Manager
- Make sure Arduino IDE was restarted after editing User_Setup.h

---

## 🎯 Summary

**You only need to edit User_Setup.h ONCE** when you first set up the hardware.

After that, your sketches just need:
```cpp
#include <TFT_eSPI.h>  // Library knows how to talk to your display
```

The library reads `User_Setup.h` automatically at compile time. This is why you configure it in the library folder, not in your sketch.

---

**Still confused? Think of it this way:**
- Your sketch = the software you're writing
- User_Setup.h = your hardware specification sheet
- The library reads the spec sheet to know how to control your hardware
