#include <FastLED.h>
#include <ESP8266WiFi.h> // برای اورکلاک (در صورت نیاز)

#define NUM_LEDS 40
#define DATA_PIN D2
#define MIC_PIN A0

// پین دکمه‌ها
#define BTN1 D5
#define BTN2 D6
#define BTN3 D7
#define BTN4 D8

CRGB leds[NUM_LEDS];

// FIRE effect تنظیمات
#define COOLING  55
#define SPARKING 120
byte heat[NUM_LEDS];

// حالت‌ها
enum Mode {
  MODE_BASS,
  MODE_RAINBOW,
  MODE_METER,
  MODE_METER_HIGH,
  MODE_COLOR_1,
  MODE_COLOR_2,
  MODE_COLOR_3,
  MODE_COLOR_4,
  MODE_FIRE,
  MODE_METEOR,
  MODE_POLICE,
  MODE_OFF
};

Mode mode = MODE_BASS;

// وضعیت کلیدها
bool last1 = false, last2 = false, last3 = false, last4 = false;
int idx1 = 0, idx2 = 0, idx3 = 0, idx4 = 0;

unsigned long lastShow = 0;

void setup() {
  Serial.begin(115200);
  delay(50);

  // اورکلاک (اختیاری، اگر می‌خواهی فعال باشد)
  system_update_cpu_freq(160);
  Serial.println("CPU set to 160MHz");

  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  FastLED.setBrightness(255);

  pinMode(BTN1, INPUT);
  pinMode(BTN2, INPUT);
  pinMode(BTN3, INPUT);
  pinMode(BTN4, INPUT);

  // تست ساده اول
  fill_solid(leds, NUM_LEDS, CRGB::Blue);
  FastLED.show();
  delay(1500);
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
  Serial.println("READY");
}

void loop() {
  // خواندن دکمه‌ها (edge detection)
  readButtons();

  // اگر حالت OFF است => خاموش بمونه و زود برگرد
  if (mode == MODE_OFF) {
    static unsigned long offLast = 0;
    // فقط هر 100ms یکبار مجدداً show کن تا کمترین مصرف CPU باشه
    if (millis() - offLast > 100) {
      offLast = millis();
      fill_solid(leds, NUM_LEDS, CRGB::Black);
      FastLED.show();
    }
    return;
  }

  // خواندن میکروفن و محاسبه amplitude (baseline smoothing)
  int mic = analogRead(MIC_PIN);
  static float baseline = 0;
  static bool baselineInit = false;
  if (!baselineInit) { baseline = mic; baselineInit = true; }

  // smoothing baseline با فکتور کوچک برای واکنش سریع
  baseline = baseline * 0.97f + mic * 0.03f;
  int amp = mic - (int)baseline;
  if (amp < 0) amp = 0;

  // اجرای حالت‌ها
  switch (mode) {
    case MODE_BASS: bassEffect(amp); break;
    case MODE_RAINBOW: rainbowEffect(amp); break;
    case MODE_METER: meterEffect(amp, 1.0f); break;
    case MODE_METER_HIGH: meterEffect(amp, 1.8f); break;
    case MODE_COLOR_1: colorPulse(amp, CHSV(160,255,255)); break; // آبی
    case MODE_COLOR_2: colorPulse(amp, CHSV(0,255,255)); break;   // قرمز
    case MODE_COLOR_3: colorPulse(amp, CHSV(96,255,255)); break;  // سبز
    case MODE_COLOR_4: colorPulse(amp, CHSV(0,0,255)); break;     // سفید
    case MODE_FIRE: fireEffect(); break;
    case MODE_METEOR: meteorEffect(); break;
    case MODE_POLICE: policeEffect(); break;
    default: break;
  }

  // لاگ برای دیباگ (دلخواه)
  Serial.print("Mic=");
  Serial.print(mic);
  Serial.print(" | Amp=");
  Serial.print(amp);
  Serial.print(" | Mode=");
  Serial.println((int)mode);

  FastLED.show();
  // تنظیم زمان کوتاه برای روان بودن افکت
  delay(5);
}

// تابع خواندن دکمه‌ها و چرخه حالت‌ها
void readButtons() {
  bool b1 = digitalRead(BTN1);
  bool b2 = digitalRead(BTN2);
  bool b3 = digitalRead(BTN3);
  bool b4 = digitalRead(BTN4);

  // ==== BTN1: BASS -> RAINBOW -> OFF ====
  if (b1 && !last1) {
    idx1 = (idx1 + 1) % 3; // سه حالت
    if (idx1 == 0) {
      mode = MODE_BASS;
      Serial.println("BTN1 -> BASS");
    } else if (idx1 == 1) {
      mode = MODE_RAINBOW;
      Serial.println("BTN1 -> RAINBOW");
    } else {
      // حالت OFF
      mode = MODE_OFF;
      fill_solid(leds, NUM_LEDS, CRGB::Black);
      FastLED.show();
      Serial.println("BTN1 -> OFF");
      // update last states and return early to avoid چند تکرار ناخواسته
      last1 = b1; last2 = b2; last3 = b3; last4 = b4;
      return;
    }
  }

  // ==== BTN2: METER -> METER_HIGH ====
  if (b2 && !last2) {
    idx2 = (idx2 + 1) % 2;
    mode = (idx2 == 0) ? MODE_METER : MODE_METER_HIGH;
    Serial.print("BTN2 -> ");
    Serial.println(idx2 == 0 ? "METER" : "METER_HIGH");
  }

  // ==== BTN3: COLOR PULSE cycle (4 رنگ) ====
  if (b3 && !last3) {
    idx3 = (idx3 + 1) % 4;
    if (idx3 == 0) mode = MODE_COLOR_1;
    if (idx3 == 1) mode = MODE_COLOR_2;
    if (idx3 == 2) mode = MODE_COLOR_3;
    if (idx3 == 3) mode = MODE_COLOR_4;
    Serial.print("BTN3 -> COLOR ");
    Serial.println(idx3 + 1);
  }

  // ==== BTN4: SPECIAL (FIRE / METEOR / POLICE) ====
  if (b4 && !last4) {
    idx4 = (idx4 + 1) % 3;
    if (idx4 == 0) mode = MODE_FIRE;
    if (idx4 == 1) mode = MODE_METEOR;
    if (idx4 == 2) mode = MODE_POLICE;
    Serial.print("BTN4 -> SPECIAL ");
    Serial.println(idx4 + 1);
  }

  last1 = b1; last2 = b2; last3 = b3; last4 = b4;
}

/* ------------------ افکت‌ها ------------------ */

void bassEffect(int amp) {
  if (amp > 15) {
    int br = map(amp, 0, 300, 40, 255);
    CHSV c = CHSV(random8(), 200, constrain(br, 40, 255));
    for (int i = 0; i < NUM_LEDS; i++) leds[i] = c;
  } else {
    for (int i = 0; i < NUM_LEDS; i++) leds[i].nscale8(200);
  }
}

void rainbowEffect(int amp) {
  static uint8_t hue = 0;
  hue += 4;
  uint8_t v = constrain(map(amp, 0, 200, 80, 255), 80, 255);
  for (int i = 0; i < NUM_LEDS; i++) leds[i] = CHSV(hue + i * 5, 255, v);
}

void meterEffect(int amp, float gain) {
  // نگاشت amp به تعداد LED روشن (اکولایزر نردبانی)
  int lvl = (int)(amp * gain / 6.0f);
  lvl = constrain(lvl, 0, NUM_LEDS);
  for (int i = 0; i < NUM_LEDS; i++) {
    if (i < lvl) leds[i] = CHSV(160, 255, 255); // آبی
    else leds[i] = CRGB::Black;
  }
}

void colorPulse(int amp, CHSV base) {
  uint8_t br = constrain(amp * 2, 30, 200);
  CHSV c = base;
  c.val = br;
  fill_solid(leds, NUM_LEDS, c);
}

/* Fire effect */
void fireEffect() {
  // Step 1. Cool down every cell a little
  for (int i = 0; i < NUM_LEDS; i++) {
    heat[i] = qsub8(heat[i], random8(0, ((COOLING * 10) / NUM_LEDS) + 2));
  }

  // Step 2. Heat from each cell drifts 'up' and diffuses a little
  for (int k = NUM_LEDS - 1; k >= 2; k--) {
    heat[k] = (heat[k - 1] + heat[k - 2] + heat[k - 2]) / 3;
  }

  // Step 3. Randomly ignite new 'sparks' near the bottom
  if (random8() < SPARKING) {
    int y = random8(7);
    heat[y] = qadd8(heat[y], random8(160, 255));
  }

  // Step 4. Map from heat to LED colors
  for (int j = 0; j < NUM_LEDS; j++) {
    byte t = heat[j];
    byte hue = scale8(t, 50);      // تبدیل به hue گرم
    byte bright = scale8(t, 255);
    leds[j] = CHSV(hue, 255, bright);
  }
}

/* Meteor simple */
void meteorEffect() {
  static int pos = 0;
  static unsigned long last = 0;
  if (millis() - last > 40) {
    last = millis();
    // کمی کل نوار رو کم نور کن
    for (int i = 0; i < NUM_LEDS; i++) leds[i].nscale8(220);
    // قرار دادن 'meteor' در pos
    leds[pos] = CRGB::White;
    pos++;
    if (pos >= NUM_LEDS) pos = 0;
  }
}

/* Police flash */
void policeEffect() {
  static unsigned long last = 0;
  static bool state = false;
  if (millis() - last > 120) {
    last = millis();
    state = !state;
    if (state) {
      // نیمه اول آبی، نیمه دوم قرمز
      for (int i = 0; i < NUM_LEDS; i++) {
        if (i < NUM_LEDS / 2) leds[i] = CRGB::Blue;
        else leds[i] = CRGB::Red;
      }
    } else {
      // معکوس
      for (int i = 0; i < NUM_LEDS; i++) {
        if (i < NUM_LEDS / 2) leds[i] = CRGB::Red;
        else leds[i] = CRGB::Blue;
      }
    }
  }
}
