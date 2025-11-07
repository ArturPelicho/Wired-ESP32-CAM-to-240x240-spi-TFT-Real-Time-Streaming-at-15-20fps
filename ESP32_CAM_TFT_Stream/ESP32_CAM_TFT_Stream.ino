/*
  ════════════════════════════════════════════════════════════════════════════════
  ESP32-CAM Real-Time TFT Video Stream
  High-Performance Camera Streaming System
  ════════════════════════════════════════════════════════════════════════════════
  
  Project: Compact real-time video streaming from ESP32-CAM to round GC9A01 display
  Author: Artur Jesero (https://github.com/ArturPelicho)
  Version: 2.1
  Date: November 2025
  License: MIT License (see LICENSE file)
  Application: General-purpose camera streaming (FPV, monitoring, embedded displays)
  
  ────────────────────────────────────────────────────────────────────────────────
  HARDWARE SPECIFICATIONS
  ────────────────────────────────────────────────────────────────────────────────
  
  Camera Module: AI-Thinker ESP32-CAM
    - Tested sensors: OV2640 (16-18 FPS), OV3660 (18-20 FPS)
    - Both sensors are fully compatible (auto-detected)
    - OV3660 recommended for better performance and image quality
  
  Display: 1.28" GC9A01 Round TFT
    - Resolution: 240×240 pixels
    - Interface: SPI (4-wire + DC, CS, RST)
    - Driver: TFT_eSPI library
  
  Wiring (ESP32-CAM → GC9A01):
    GPIO 15 → SDA (MOSI)
    GPIO 13 → SCL (SCLK)
    GPIO 14 → CS
    GPIO 2  → DC
    GPIO 12 → RST
    3.3V    → VCC
    GND     → GND
  
  ────────────────────────────────────────────────────────────────────────────────
  PERFORMANCE METRICS
  ────────────────────────────────────────────────────────────────────────────────
  
  With OV2640:  16-18 FPS @ 240×240, JPEG quality 10
  With OV3660:  18-20 FPS @ 240×240, JPEG quality 10
  
  Latency:      ~120-160ms (capture to display)
  CPU Usage:    97-99% (high utilization normal for real-time streaming)
  OSD Overhead: <1% (flicker-free fixed bar implementation)
  
  ────────────────────────────────────────────────────────────────────────────────
  ACKNOWLEDGEMENTS & CREDITS
  ────────────────────────────────────────────────────────────────────────────────
  
  This project builds upon excellent open-source libraries:
  
  1. TFT_eSPI by Bodmer
     GitHub: https://github.com/Bodmer/TFT_eSPI
     License: FreeBSD
     Used for: Fast SPI display rendering with GC9A01 driver support
     Adapted: User_Setup.h configuration for ESP32-CAM pin mapping
  
  2. JPEGDEC by Larry Bank (BitBank)
     GitHub: https://github.com/bitbank2/JPEGDEC
     License: Apache 2.0
     Used for: High-speed JPEG decoding with zero-copy rendering
     Adapted: JPEGDraw() callback pattern for direct-to-display rendering
  
  3. ESP32 Camera Driver by Espressif Systems
     GitHub: https://github.com/espressif/esp32-camera
     License: Apache 2.0
     Used for: OV2640/OV3660 camera interface and frame capture
     Adapted: Sensor optimization settings for low-latency streaming
  
  Technical Resources:
  - AI-Thinker ESP32-CAM pinout: https://github.com/raphaelbs/esp32-cam-ai-thinker
  - GC9A01 driver configuration from TFT_eSPI examples
  - Zero-copy decode pattern from JPEGDEC library examples
  
  ────────────────────────────────────────────────────────────────────────────────
  FEATURES
  ────────────────────────────────────────────────────────────────────────────────
  
  ✓ Real-time video streaming at 16-20 FPS (sensor dependent)
  ✓ Flicker-free OSD with performance metrics (FPS, CPU usage)
  ✓ Fixed black bar at bottom (protected from video rendering)
  ✓ Color-coded CPU monitoring (Green/Yellow/Red)
  ✓ Zero-copy JPEG decoding for maximum efficiency
  ✓ Double-buffered frame capture for smooth streaming
  ✓ Optimized for circular GC9A01 display geometry
  ✓ Auto-detection of OV2640/OV3660 sensors
  
  ────────────────────────────────────────────────────────────────────────────────
  SETUP INSTRUCTIONS
  ────────────────────────────────────────────────────────────────────────────────
  
  1. Install Required Libraries (Arduino IDE Library Manager):
     - TFT_eSPI by Bodmer
     - JPEGDEC by BitBank
  
  2. Configure TFT_eSPI for GC9A01 (ONE-TIME SETUP):
     Location: Documents/Arduino/libraries/TFT_eSPI/User_Setup.h
     
     a) Enable GC9A01 driver (~line 67):
        //#define ILI9341_DRIVER    // Comment out
        #define GC9A01_DRIVER      // Uncomment
     
     b) Set display resolution (~line 95):
        #define TFT_WIDTH  240
        #define TFT_HEIGHT 240
     
     c) Configure ESP32-CAM pins (~line 220):
        #define TFT_MOSI 15  // SDA
        #define TFT_SCLK 13  // SCL
        #define TFT_CS   14  // CS
        #define TFT_DC    2  // DC
        #define TFT_RST  12  // RST
        #define TFT_BL   -1  // Backlight (always on)
  
  3. Upload:
     - Board: Tools → ESP32 Arduino → AI Thinker ESP32-CAM
     - Connect GPIO 0 to GND, press RESET (enter flash mode)
     - Upload sketch
     - Disconnect GPIO 0 from GND, press RESET (run mode)
  
  ────────────────────────────────────────────────────────────────────────────────
  TECHNICAL IMPLEMENTATION
  ────────────────────────────────────────────────────────────────────────────────
  
  Video Rendering:
  - JPEG frames decoded via JPEGDEC library callback
  - Direct rendering to display (zero intermediate buffers)
  - Clipped at Y=210 to preserve OSD region
  
  OSD Implementation:
  - Fixed 30px black bar at Y=210-240 (bottom of display)
  - Text drawn directly on protected region
  - Updates only when integer values change (anti-flicker)
  - Positioned for circular display visibility
  
  Memory Architecture:
  - 2× PSRAM frame buffers (double buffering)
  - Zero-copy JPEG decode via callback
  - No sprite buffers (direct screen rendering)
  
  ════════════════════════════════════════════════════════════════════════════════
*/

#include "esp_camera.h"
#include <TFT_eSPI.h>
#include <JPEGDEC.h>

// Camera pins for AI-Thinker ESP32-CAM (default)
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// Display and decoder
TFT_eSPI tft = TFT_eSPI();
JPEGDEC jpeg;

// Performance tracking
unsigned long frameCount = 0;
unsigned long lastFpsTime = 0;
float currentFps = 0;
float cpuUsage = 0;
int lastDisplayedFps = -1;      // Track last displayed INTEGER value
int lastDisplayedCpu = -1;      // Track last displayed INTEGER value
unsigned long loopStartTime = 0;
unsigned long totalLoopTime = 0;
unsigned long loopCount = 0;

// Display dimensions (match your GC9A01 240x240)
#define SCREEN_WIDTH  240
#define SCREEN_HEIGHT 240

// OSD settings - Fixed black bar at bottom of circular display
#define OSD_BAR_HEIGHT 30        // Height of black bar at bottom
#define OSD_BAR_Y (SCREEN_HEIGHT - OSD_BAR_HEIGHT)  // Start at Y=210
#define OSD_TEXT_Y (OSD_BAR_Y + 11)  // Text position inside bar (centered vertically)
// For circular display, text must be centered to be visible
// At Y=218 (text center), visible width ≈ 150px, so keep text centered around X=120
#define OSD_TEXT_X_CENTER 120    // Center of screen
#define OSD_TEXT_SPACING 50      // Spacing between FPS and CPU text

// JPEG decode callback - draws decoded blocks directly to TFT
int JPEGDraw(JPEGDRAW *pDraw) {
  // pDraw->pPixels points to decoded RGB565 (big-endian) pixels
  // pushImage expects a pointer to 16-bit color data.
  
  // Only draw image ABOVE the OSD bar (don't overwrite it)
  if (pDraw->y < OSD_BAR_Y) {
    // Clip height if block would overlap the OSD bar
    int drawHeight = pDraw->iHeight;
    if (pDraw->y + drawHeight > OSD_BAR_Y) {
      drawHeight = OSD_BAR_Y - pDraw->y;
    }
    if (drawHeight > 0) {
      tft.pushImage(pDraw->x, pDraw->y, pDraw->iWidth, drawHeight, (uint16_t *)pDraw->pPixels);
    }
  }
  return 1; // Continue decoding
}

void setup() {
  Serial.begin(115200);
  Serial.println("\n\nESP32-CAM to TFT Stream Starting...");

  // Initialize TFT
  tft.init();
  tft.setRotation(0); // change if needed
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(20, 100);
  tft.println("Initializing");
  tft.setCursor(20, 130);
  tft.println("Camera...");

  // Camera configuration
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG; // JPEG for fastest transfers

  // Use 240x240 to match the TFT; reduce size for higher FPS
  config.frame_size = FRAMESIZE_240X240;
  config.jpeg_quality = 10; // 0-63 lower = better quality
  config.fb_count = 2;      // double buffering
  config.grab_mode = CAMERA_GRAB_LATEST;

  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed: 0x%x\n", err);
    tft.fillScreen(TFT_RED);
    tft.setCursor(20, 100);
    tft.println("Camera");
    tft.setCursor(20, 130);
    tft.println("FAILED!");
    while (1) delay(1000);
  }

  Serial.println("Camera initialized successfully");

  // Optimize some sensor settings for consistent streaming
  sensor_t * s = esp_camera_sensor_get();
  if (s) {
    s->set_brightness(s, 0);
    s->set_contrast(s, 0);
    s->set_saturation(s, 0);
    s->set_special_effect(s, 0);
    s->set_whitebal(s, 1);
    s->set_awb_gain(s, 1);
    s->set_wb_mode(s, 0);
    s->set_exposure_ctrl(s, 1);
    s->set_aec2(s, 0);
    s->set_ae_level(s, 0);
    s->set_aec_value(s, 300);
    s->set_gain_ctrl(s, 1);
    s->set_agc_gain(s, 0);
    s->set_gainceiling(s, (gainceiling_t)0);
    s->set_bpc(s, 0);
    s->set_wpc(s, 1);
    s->set_raw_gma(s, 1);
    s->set_lenc(s, 1);
    s->set_hmirror(s, 0);
    s->set_vflip(s, 0);
    s->set_dcw(s, 1);
    s->set_colorbar(s, 0);
  }

  // Ready
  tft.fillScreen(TFT_GREEN);
  tft.setCursor(40, 100);
  tft.println("Ready!");
  delay(1000);
  tft.fillScreen(TFT_BLACK);

  // Draw permanent black bar at bottom for OSD (never gets overwritten)
  tft.fillRect(0, OSD_BAR_Y, SCREEN_WIDTH, OSD_BAR_HEIGHT, TFT_BLACK);
  
  // Draw initial OSD text centered on the black bar (visible on circular display)
  tft.setTextSize(1);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setCursor(OSD_TEXT_X_CENTER - OSD_TEXT_SPACING, OSD_TEXT_Y);
  tft.print("FPS:--");
  tft.setCursor(OSD_TEXT_X_CENTER + 5, OSD_TEXT_Y);
  tft.print("CPU:--%");

  Serial.println("Starting stream...");
  lastFpsTime = millis();
}

void loop() {
  loopStartTime = micros(); // Track loop start for CPU usage
  
  // Capture frame
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Camera capture failed");
    delay(10);
    return;
  }

  // Decode JPEG from framebuffer and draw via callback
  if (jpeg.openRAM((uint8_t *)fb->buf, fb->len, JPEGDraw)) {
    jpeg.setPixelType(RGB565_BIG_ENDIAN);
    jpeg.decode(0, 0, 0);
    jpeg.close();
    frameCount++;
  }

  // Return frame buffer to driver
  esp_camera_fb_return(fb);

  // Calculate CPU usage (time spent in loop vs. total time)
  unsigned long loopEndTime = micros();
  totalLoopTime += (loopEndTime - loopStartTime);
  loopCount++;

  // Update FPS and CPU usage VALUES once a second
  unsigned long currentTime = millis();
  if (currentTime - lastFpsTime >= 1000) {
    currentFps = frameCount * 1000.0 / (currentTime - lastFpsTime);
    
    // Calculate CPU usage percentage
    unsigned long totalElapsed = (currentTime - lastFpsTime) * 1000; // Convert to microseconds
    if (totalElapsed > 0) {
      cpuUsage = (totalLoopTime * 100.0) / totalElapsed;
      if (cpuUsage > 100) cpuUsage = 100; // Cap at 100%
    }
    
    Serial.printf("FPS: %.1f | CPU: %.1f%%\n", currentFps, cpuUsage);
    
    // Reset counters
    frameCount = 0;
    totalLoopTime = 0;
    loopCount = 0;
    lastFpsTime = currentTime;
  }

  // Round to integers for display
  int roundedFps = (int)(currentFps + 0.5);  // Round to nearest integer
  int roundedCpu = (int)(cpuUsage + 0.5);    // Round to nearest integer

  // Update OSD text only when values change (draw directly on black bar)
  if (roundedFps != lastDisplayedFps || roundedCpu != lastDisplayedCpu) {
    lastDisplayedFps = roundedFps;
    lastDisplayedCpu = roundedCpu;
    
    // Draw FPS text centered-left on permanent black bar
    tft.setTextSize(1);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setCursor(OSD_TEXT_X_CENTER - OSD_TEXT_SPACING, OSD_TEXT_Y);
    tft.printf("FPS:%d  ", lastDisplayedFps);
    
    // Draw CPU usage text centered-right with color coding
    tft.setCursor(OSD_TEXT_X_CENTER + 5, OSD_TEXT_Y);
    uint16_t cpuColor = (lastDisplayedCpu > 90) ? TFT_RED : (lastDisplayedCpu > 75) ? TFT_YELLOW : TFT_GREEN;
    tft.setTextColor(cpuColor, TFT_BLACK);
    tft.printf("CPU:%d%%  ", lastDisplayedCpu);
  }

  // Small delay to yield
  delay(1);
}


