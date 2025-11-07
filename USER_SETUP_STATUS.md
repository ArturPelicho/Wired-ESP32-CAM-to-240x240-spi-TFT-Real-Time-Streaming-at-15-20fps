# ✅ User_Setup.h Configuration Complete (Partial)

## File Location
```
C:\Users\<YourUsername>\Documents\Arduino\libraries\TFT_eSPI\User_Setup.h
```

> **Note:** Replace `<YourUsername>` with your actual Windows username.
> To find it: Open Arduino IDE → File → Preferences → Note your "Sketchbook location"

---

## ✅ Changes Made

### 1. Display Driver (Line ~63)
```cpp
// OLD:
#define ILI9341_DRIVER

// NEW:
//#define ILI9341_DRIVER       // DISABLED
#define GC9A01_DRIVER         // ✅ ENABLED for your 240x240 round display
```

### 2. Display Resolution (Line ~90)
```cpp
// NEW - Added:
#define TFT_WIDTH  240   // ✅ GC9A01 240 x 240
#define TFT_HEIGHT 240   // ✅ GC9A01 240 x 240
```

### 3. Pin Configuration (Line ~220)
```cpp
// ✅ ESP32-CAM + GC9A01 Configuration (Smart Ballistic Archery Night Vision)
#define TFT_MOSI 15   // ✅ SDA pin on display
#define TFT_SCLK 13   // ✅ SCL pin on display (you said GPIO 13)
#define TFT_RST  12   // ✅ RES pin on display
#define TFT_BL   -1   // ✅ BLK pin (backlight)
```

---

## ⚠️ MISSING INFORMATION - Please Confirm

I've configured most pins based on your info, but I need to know:

### Your Display Pins:
```
Display Pin → ESP32-CAM GPIO
━━━━━━━━━━━━━━━━━━━━━━━━━━━━
VCC  → 3.3V           ✅ Power
GND  → GND            ✅ Ground
SCL  → GPIO 13        ✅ Confirmed (Clock)
SDA  → GPIO 15        ✅ Confirmed (MOSI Data)
RES  → GPIO 12        ✅ Confirmed (Reset)
DC   → GPIO ???       ⚠️ NEED THIS - Data/Command select
CS   → GPIO ???       ⚠️ NEED THIS - Chip Select
BLK  → ???            ⚠️ Optional - Backlight control
```

### I Made Educated Guesses:
I temporarily set:
- `TFT_CS   14` (Chip Select)
- `TFT_DC    2` (Data/Command)
- `TFT_BL   -1` (Backlight - assumes it's connected directly to 3.3V)

**These might be WRONG!** Please tell me your actual wiring.

---

## ⚠️ ESP32-CAM Pin Constraints

**Pins ALREADY USED by the camera** (avoid these):
```
Camera Uses: 0, 4, 5, 18, 19, 21, 22, 23, 25, 26, 27, 32, 34-39
```

**Safe pins for TFT on ESP32-CAM:**
```
Available: 1, 2, 3, 12, 13, 14, 15, 16, 33
```

Your current assignments:
- ✅ GPIO 15 (MOSI/SDA) - Safe
- ✅ GPIO 13 (SCLK/SCL) - Safe
- ✅ GPIO 12 (RST/RES) - Safe
- ⚠️ GPIO 14 (CS) - Safe IF you actually use it
- ⚠️ GPIO 2 (DC) - Safe IF you actually use it

---

## 🔍 How to Find Your CS and DC Pins

### Method 1: Check Your Wiring Physically
Look at which ESP32-CAM GPIO pins your CS and DC wires are connected to.

### Method 2: Common Configurations
If you followed a tutorial, these are typical:

**Option A (common):**
```cpp
CS → GPIO 14
DC → GPIO 2
```

**Option B (alternative):**
```cpp
CS → GPIO 33
DC → GPIO 14
```

**Option C (another common one):**
```cpp
CS → GPIO 5   // ⚠️ CONFLICTS with camera Y4_GPIO_NUM
DC → GPIO 27  // ⚠️ CONFLICTS with camera SIOC_GPIO_NUM
```

---

## 🎯 What to Do Next

### Step 1: Tell me your CS and DC pins
Reply with:
```
CS is connected to GPIO __
DC is connected to GPIO __
BLK is connected to GPIO __ (or directly to 3.3V)
```

### Step 2: I'll update User_Setup.h with correct values

### Step 3: Upload your sketch and test!

---

## 📝 Quick Reference: Your Display Pinout

```
GC9A01 Display (240x240 Round)
┌─────────────┐
│   ●     ●   │  1. BLK (Backlight)    → 3.3V or GPIO
│             │  2. CS  (Chip Select)  → GPIO ??? ⚠️
│   Screen    │  3. DC  (Data/Command) → GPIO ??? ⚠️
│             │  4. RES (Reset)        → GPIO 12 ✅
│   ●     ●   │  5. SDA (MOSI)         → GPIO 15 ✅
└─────────────┘  6. SCL (Clock)        → GPIO 13 ✅
                 7. VCC (Power)        → 3.3V    ✅
                 8. GND (Ground)       → GND     ✅
```

---

## 🔧 Current User_Setup.h Status

**File:** `C:\Users\<YourUsername>\Documents\Arduino\libraries\TFT_eSPI\User_Setup.h`

> **Note:** Replace `<YourUsername>` with your actual Windows username.

**Status:** 80% Complete ⚠️

**What's Done:**
- ✅ GC9A01 driver enabled
- ✅ Display size set (240x240)
- ✅ MOSI pin set (GPIO 15)
- ✅ SCLK pin set (GPIO 13)
- ✅ RST pin set (GPIO 12)

**What's Needed:**
- ⚠️ Confirm CS pin (currently set to GPIO 14 - is this correct?)
- ⚠️ Confirm DC pin (currently set to GPIO 2 - is this correct?)
- ⚠️ Confirm BLK pin (currently -1, meaning always on)

**Once confirmed, you're ready to upload and test!**
