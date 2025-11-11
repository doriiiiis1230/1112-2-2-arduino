// 腳位設定
const int buttonPin = 7;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

// 按鈕去彈跳設定
int buttonState = 0;
int lastButtonState = 0;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

// 模式：0=常亮, 1=慢閃, 2=中閃, 3=快閃
int mode = 0;

// 閃爍控制
unsigned long lastBlinkTime = 0;
bool ledOn = true;

// 閃爍速度 (毫秒)
unsigned long blinkInterval = 1000; // 初始為慢閃設定

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); // 內建上拉
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  setColor(0, 255, 0); // 初始為綠色常亮
}

void loop() {
  // ===== 按鈕讀取 + 去彈跳 =====
  int reading = digitalRead(buttonPin);
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) { // 按下按鈕
        mode++;
        if (mode > 3) mode = 0; // 循環回起點
        setMode(mode);
      }
    }
  }
  lastButtonState = reading;

  // ===== 根據模式執行 =====
  if (mode > 0) {
    blinkGreen();
  }
}

// ===== 共陽 RGB LED 顏色設定 =====
void setColor(int r, int g, int b) {
  analogWrite(redPin, 255 - r);
  analogWrite(greenPin, 255 - g);
  analogWrite(bluePin, 255 - b);
}

// ===== 設定模式對應的閃爍速度 =====
void setMode(int m) {
  switch (m) {
    case 0: // 常亮
      setColor(0, 255, 0);
      ledOn = true;
      break;
    case 1: // 慢閃
      blinkInterval = 1000; // 1 秒
      ledOn = true;
      break;
    case 2: // 中閃
      blinkInterval = 500; // 0.5 秒
      ledOn = true;
      break;
    case 3: // 快閃
      blinkInterval = 200; // 0.2 秒
      ledOn = true;
      break;
  }
}

// ===== 閃爍控制 =====
void blinkGreen() {
  if (millis() - lastBlinkTime >= blinkInterval) {
    lastBlinkTime = millis();
    ledOn = !ledOn;
    if (ledOn) {
      setColor(0, 255, 0); // 綠色亮
    } else {
      setColor(0, 0, 0);   // 熄滅
    }
  }
}
