# 🔌 ESP32-CAM to GC9A01 Wiring Guide

## ✅ Configuration Status: 100% Complete!

This guide documents the complete, tested wiring configuration for the ESP32-CAM + GC9A01 display streaming system.

---

## 📌 Complete Pin Configuration

```
GC9A01 Round Display (1.28" 240x240)

Pin Layout (top to bottom):
┌────────────┐
│  1. BLK    │  Backlight → 3.3V (Always On)
│  2. CS     │  Chip Select → GPIO 14 ✅
│  3. DC     │  Data/Command → GPIO 2 ✅
│  4. RES    │  Reset → GPIO 12 ✅
│  5. SDA    │  MOSI (Data Out) → GPIO 15 ✅
│  6. SCL    │  Clock → GPIO 13 ✅
│  7. VCC    │  Power → 3.3V ✅
│  8. GND    │  Ground → GND ✅
└────────────┘
```

---

## ✅ Complete Wiring Table

| Display Pin | Description | ESP32-CAM Pin | Notes |
|-------------|-------------|---------------|-------|
| **VCC** | Power (3.3V) | **3.3V** | ⚠️ Never use 5V! |
| **GND** | Ground | **GND** | Common ground |
| **SCL** | SPI Clock | **GPIO 13** | SPI Clock signal |
| **SDA** | SPI Data (MOSI) | **GPIO 15** | Data output to display |
| **RES** | Reset | **GPIO 12** | Hardware reset |
| **DC** | Data/Command | **GPIO 2** | Command/Data select |
| **CS** | Chip Select | **GPIO 14** | SPI chip select |
| **BLK** | Backlight | **3.3V** | Always on (or use GPIO for PWM control) |

---

## ESP32-CAM Pin Reference

### 🔴 DO NOT USE - Camera Occupied Pins
```
GPIO 0  - XCLK
GPIO 4  - Y3
GPIO 5  - Y4
GPIO 18 - Y2
GPIO 19 - Y5
GPIO 21 - Y7
GPIO 22 - PCLK
GPIO 23 - HREF
GPIO 25 - VSYNC
GPIO 26 - SIOD
GPIO 27 - SIOC
GPIO 32 - PWDN
GPIO 34 - Y9 (input only)
GPIO 35 - Y8 (input only)
GPIO 36 - Y6 (input only)
GPIO 39 - Y7 (input only)
```

### 🟢 SAFE TO USE - Available GPIOs
```
GPIO 1  - TX (use with caution - serial communication)
GPIO 2  - Safe ✅ (USED: TFT DC)
GPIO 3  - RX (use with caution - serial communication)
GPIO 12 - Safe ✅ (USED: TFT RST)
GPIO 13 - Safe ✅ (USED: TFT SCL)
GPIO 14 - Safe ✅ (USED: TFT CS)
GPIO 15 - Safe ✅ (USED: TFT SDA)
GPIO 16 - Safe ✅ (Available for future use)
GPIO 33 - Safe ✅ (Available for future use)
```

---

## 🎯 Tested & Verified Configuration

This project uses the following tested configuration:

```cpp
// TFT_eSPI User_Setup.h Configuration
#define TFT_MOSI 15   // SDA pin on display
#define TFT_SCLK 13   // SCL pin on display
#define TFT_CS   14   // CS pin (Chip Select)
#define TFT_DC   2    // DC pin (Data/Command)
#define TFT_RST  12   // RES pin (Reset)
#define TFT_BL   -1   // BLK connected directly to 3.3V (always on)
```

### Alternative Configurations (For Reference)

If you need to use different pins due to hardware constraints:

**Option B:**
```cpp
CS  → GPIO 33
DC  → GPIO 14
BLK → GPIO 16 (PWM control for brightness)
```

**Option C:**
```cpp
CS  → GPIO 16
DC  → GPIO 33
BLK → 3.3V (always on)
```

⚠️ **Remember:** Avoid camera-occupied pins (see list below)

---

## 🔧 Step-by-Step Wiring Instructions

### Before You Start
⚠️ **IMPORTANT:** Always disconnect power before wiring!

### Wiring Sequence (Recommended Order)

1. **Power Connections First** (Safety)
   - Connect **GND** (Display Pin 8) → ESP32-CAM **GND**
   - Connect **VCC** (Display Pin 7) → ESP32-CAM **3.3V**

2. **SPI Data Lines**
   - Connect **SCL** (Display Pin 6) → ESP32-CAM **GPIO 13**
   - Connect **SDA** (Display Pin 5) → ESP32-CAM **GPIO 15**

3. **Control Signals**
   - Connect **RES** (Display Pin 4) → ESP32-CAM **GPIO 12**
   - Connect **DC** (Display Pin 3) → ESP32-CAM **GPIO 2**
   - Connect **CS** (Display Pin 2) → ESP32-CAM **GPIO 14**

4. **Backlight** (Optional)
   - Connect **BLK** (Display Pin 1) → ESP32-CAM **3.3V** (always on)
   - *Alternative:* Connect to GPIO 16 for PWM brightness control

### Wire Verification Checklist
After wiring, verify each connection:
- [ ] GND → GND
- [ ] VCC → 3.3V (NOT 5V!)
- [ ] SCL → GPIO 13
- [ ] SDA → GPIO 15
- [ ] RES → GPIO 12
- [ ] DC → GPIO 2
- [ ] CS → GPIO 14
- [ ] BLK → 3.3V

---

## Visual Pin Layout

```
ESP32-CAM Board (Top View)
                    
    ┌─────────────────────┐
    │                     │
    │  Camera Module ●    │
    │                     │
    │  ┌───────────────┐  │
    │  │ ESP32 Chip    │  │
    │  └───────────────┘  │
    │                     │
    ├─ GPIO 0            ─┤  Camera XCLK (Reserved)
    ├─ GPIO 2    ← DC ✅ ─┤  ✅ TFT Data/Command
    ├─ GPIO 4            ─┤  Camera Y3 (Reserved)
    ├─ GPIO 12   ← RST ✅─┤  ✅ TFT Reset
    ├─ GPIO 13   ← SCL ✅─┤  ✅ TFT Clock
    ├─ GPIO 14   ← CS ✅ ─┤  ✅ TFT Chip Select
    ├─ GPIO 15   ← SDA ✅─┤  ✅ TFT MOSI
    ├─ GPIO 16           ─┤  Available
    ├─ 3.3V   ← VCC+BLK ✅┤  ✅ TFT Power + Backlight
    ├─ GND     ← GND ✅  ─┤  ✅ TFT Ground
    └─────────────────────┘
```

---

## 📸 Connection Diagram

```
GC9A01 Display          ESP32-CAM
┌──────────┐           ┌──────────┐
│ BLK      │─────────→ │ 3.3V     │
│ CS       │─────────→ │ GPIO 14  │
│ DC       │─────────→ │ GPIO 2   │
│ RES      │─────────→ │ GPIO 12  │
│ SDA      │─────────→ │ GPIO 15  │
│ SCL      │─────────→ │ GPIO 13  │
│ VCC      │─────────→ │ 3.3V     │
│ GND      │─────────→ │ GND      │
└──────────┘           └──────────┘
```

---

## 🚨 Critical Safety & Technical Notes

### ⚡ Power Requirements
- **ONLY 3.3V** - GC9A01 is NOT 5V tolerant!
- **5V will damage the display permanently**
- Use multimeter to verify voltage if unsure
- Recommended: 5V 2A power supply for ESP32-CAM (board regulates to 3.3V)

### 🔴 Pin Conflicts to Avoid
- **Never use GPIO 0, 4, 5, 18, 19, 21, 22, 23, 25, 26, 27, 32** - Camera occupied
- **Never use GPIO 34-39** - Input-only, cannot output to TFT
- Safe pins: 1, 2, 3, 12, 13, 14, 15, 16, 33

### 💡 Backlight Options
- **Simple (Recommended):** BLK → 3.3V (always on, no software control)
- **Advanced:** BLK → GPIO 16 with PWM (brightness control in code)
  - Requires additional code: `ledcSetup()` and `ledcWrite()`

### 🔧 Troubleshooting Connection Issues

**Display stays completely blank:**
- Check 3.3V power with multimeter
- Verify GND connection
- Confirm BLK connected to 3.3V or GPIO

**Display shows garbage/random pixels:**
- Wrong display driver selected (verify GC9A01_DRIVER is enabled)
- Loose SPI connections (SCL, SDA)
- Check TFT_WIDTH and TFT_HEIGHT = 240

**Display works but no camera image:**
- TFT is working! Camera initialization issue
- Check serial monitor for error messages
- Verify camera module is properly seated

**Partial image or flickering:**
- Insufficient power supply (use 2A minimum)
- Poor quality jumper wires (try shorter/thicker wires)
- ESP32-CAM brownout (add capacitor near power pins)

---

## ✅ First Boot Test Sequence

After wiring and uploading the sketch:

1. **Power On** - ESP32-CAM LED should light up
2. **Initialization** (2-3 seconds):
   - Display shows "Initializing Camera..." (white text, black background)
3. **Camera Ready**:
   - Display briefly shows "Ready!" (green screen)
4. **Live Streaming Starts**:
   - Camera feed appears at 16-20 FPS
   - Bottom overlay shows: FPS, CPU usage (color-coded)
   - Green text = Normal, Yellow = High load, Red = Critical

### Expected Performance
- **FPS:** 16-18 (OV2640) or 18-20 (OV3660)
- **CPU:** 97-99% (normal for real-time video)
- **Latency:** ~120-160ms from capture to display

---

## 🎓 Understanding User_Setup.h Configuration

The wiring above corresponds to these settings in TFT_eSPI's `User_Setup.h`:

```cpp
// Display Driver
#define GC9A01_DRIVER        // Round 240x240 display

// Display Resolution
#define TFT_WIDTH  240
#define TFT_HEIGHT 240

// Pin Configuration (matching your wiring)
#define TFT_MOSI 15          // SDA
#define TFT_SCLK 13          // SCL
#define TFT_CS   14          // CS
#define TFT_DC   2           // DC
#define TFT_RST  12          // RES
#define TFT_BL   -1          // BLK connected to 3.3V (always on)
```

See **SETUP_GUIDE.md** for detailed User_Setup.h editing instructions.
