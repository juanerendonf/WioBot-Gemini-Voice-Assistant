#include <TFT_eSPI.h>
#include <rpcWiFi.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

// --- CREDENTIALS (Fill in your details here) ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* apiKey = "YOUR_GEMINI_API_KEY";
const char* host = "generativelanguage.googleapis.com";

// --- FULL ROOT CERTIFICATE GTS ROOT R1 (Google Trust Services) ---
const char* root_ca = \
"-----BEGIN CERTIFICATE-----\n" \
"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\n" \
"-----END CERTIFICATE-----\n";

// --- AUDIO CONFIGURATION (3.5 sec at 10000 Hz, 16-bit linear PCM mono = 70 KB) ---
const int SAMPLE_RATE = 10000;
const int NUM_SAMPLES = 35000; // 3.5 seconds at 10000 Hz
const int DATA_SIZE = NUM_SAMPLES * 2;
const int WAV_HEADER_SIZE = 44;
uint8_t wavBuffer[WAV_HEADER_SIZE + DATA_SIZE];

const char b64_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

TFT_eSPI tft;
TFT_eSprite faceSprite = TFT_eSprite(&tft);

// --- STATE & ANIMATION VARIABLES ---
String currentEmotion = "HAPPY";
float currentGazeX = 0;
float targetGazeX = 0;
unsigned long lastActivity = 0;
unsigned long nextBlink = 0;
unsigned long nextEyeMove = 0;
bool isAsleep = false;

// --- FUNCTION PROTOTYPES ---
void recordAudio();
size_t encodeBase64(const uint8_t* input, size_t length, char* output);
String sendAudioToGemini();
void parseAndDisplay(String fullText);
void drawEmotion(String emotion, int offsetX = 0, bool blink = false);
void updateIdleAnimation();
void playEmotionSound(String emotion);
void showText(String text);

void setup() {
  pinMode(WIO_KEY_A, INPUT_PULLUP);
  pinMode(WIO_BUZZER, OUTPUT);
  pinMode(WIO_MIC, INPUT);
  randomSeed(analogRead(WIO_MIC));

  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);

  faceSprite.setColorDepth(1);
  faceSprite.createSprite(320, 165);

  drawEmotion("THINKING");
  showText("Connecting...");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(200);

  WiFi.begin(ssid, password);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    attempts++;
    if (attempts % 20 == 0) {
      WiFi.disconnect();
      delay(200);
      WiFi.begin(ssid, password);
    }
  }

  currentEmotion = "HAPPY";
  drawEmotion(currentEmotion);
  playEmotionSound("HAPPY");
  showText("Press A to speak");

  lastActivity = millis();
  nextBlink = millis() + 3000;
  nextEyeMove = millis() + 4500;
}

void loop() {
  if (digitalRead(WIO_KEY_A) == LOW) {
    isAsleep = false;
    currentGazeX = 0;
    targetGazeX = 0;

    recordAudio();
    drawEmotion("THINKING");
    playEmotionSound("THINKING");
    showText("Thinking...");

    String response = sendAudioToGemini();
    parseAndDisplay(response);

    lastActivity = millis();
    nextBlink = millis() + random(3000, 5000);
    nextEyeMove = millis() + random(4000, 7000);
    delay(250);
  } else {
    updateIdleAnimation();
  }
}

void updateIdleAnimation() {
  unsigned long now = millis();

  if (!isAsleep && (now - lastActivity > 25000)) {
    isAsleep = true;
    currentGazeX = 0;
    targetGazeX = 0;
    drawEmotion("ASLEEP");
    showText("zZz... Press A");
    tone(WIO_BUZZER, 330, 120);
    return;
  }

  if (isAsleep) return;

  if (abs(targetGazeX - currentGazeX) > 0.2) {
    currentGazeX += (targetGazeX - currentGazeX) * 0.25;
    drawEmotion(currentEmotion, (int)currentGazeX, false);
    delay(16);
  }

  if (now >= nextEyeMove) {
    int options[] = {-18, -9, 0, 0, 9, 18};
    targetGazeX = options[random(0, 6)];
    nextEyeMove = millis() + random(2800, 5500);
  }

  if (now >= nextBlink) {
    drawEmotion(currentEmotion, (int)currentGazeX, true);
    delay(95);
    drawEmotion(currentEmotion, (int)currentGazeX, false);
    nextBlink = millis() + random(3000, 5500);
  }
}

void recordAudio() {
  drawEmotion("LISTENING");
  showText("Listening...");
  tone(WIO_BUZZER, 1000, 80);
  delay(100); // Wait for beep to finish before capturing

  uint32_t dataSize = DATA_SIZE;
  uint32_t fileSize = dataSize + 36;
  memcpy(wavBuffer, "RIFF", 4);
  memcpy(wavBuffer + 4, &fileSize, 4);
  memcpy(wavBuffer + 8, "WAVEfmt ", 8);
  uint32_t fmtSize = 16; uint16_t audioFmt = 1; uint16_t numChannels = 1;
  uint32_t byteRate = SAMPLE_RATE * 2; uint16_t blockAlign = 2; uint16_t bitsPerSample = 16;
  memcpy(wavBuffer + 16, &fmtSize, 4);
  memcpy(wavBuffer + 20, &audioFmt, 2);
  memcpy(wavBuffer + 22, &numChannels, 2);
  memcpy(wavBuffer + 24, &SAMPLE_RATE, 4);
  memcpy(wavBuffer + 28, &byteRate, 4);
  memcpy(wavBuffer + 32, &blockAlign, 2);
  memcpy(wavBuffer + 34, &bitsPerSample, 2);
  memcpy(wavBuffer + 36, "data", 4);
  memcpy(wavBuffer + 40, &dataSize, 4);

  // Measure real resting midpoint in 16 quick readings
  long sum = 0;
  for (int k = 0; k < 16; k++) {
    sum += analogRead(WIO_MIC);
    delayMicroseconds(50);
  }
  int center = sum / 16;

  unsigned long interval = 1000000 / SAMPLE_RATE; // 100 us per sample (10 kHz)
  for (int i = 0; i < NUM_SAMPLES; i++) {
    unsigned long startMicros = micros();
    int raw = analogRead(WIO_MIC);
    // Clean linear gain (<< 5 avoids loud noise clipping)
    int16_t sample16 = (int16_t)constrain((raw - center) << 5, -32768, 32767);
    wavBuffer[WAV_HEADER_SIZE + i * 2] = (uint8_t)(sample16 & 0xFF);
    wavBuffer[WAV_HEADER_SIZE + i * 2 + 1] = (uint8_t)((sample16 >> 8) & 0xFF);
    while (micros() - startMicros < interval);
  }
  tone(WIO_BUZZER, 600, 80);
}

size_t encodeBase64(const uint8_t* input, size_t length, char* output) {
  size_t i = 0, j = 0;
  while (i < length) {
    uint32_t octet_a = i < length ? input[i++] : 0;
    uint32_t octet_b = i < length ? input[i++] : 0;
    uint32_t octet_c = i < length ? input[i++] : 0;
    uint32_t triple = (octet_a << 0x10) + (octet_b << 0x08) + octet_c;

    output[j++] = b64_alphabet[(triple >> 3 * 6) & 0x3F];
    output[j++] = b64_alphabet[(triple >> 2 * 6) & 0x3F];
    output[j++] = (i > length + 1) ? '=' : b64_alphabet[(triple >> 1 * 6) & 0x3F];
    output[j++] = (i > length) ? '=' : b64_alphabet[(triple >> 0 * 6) & 0x3F];
  }
  output[j] = '\0';
  return j;
}

String sendAudioToGemini() {
  WiFiClientSecure client;
  client.setCACert(root_ca);
  client.setTimeout(30000);

  if (!client.connect(host, 443)) {
    return "[SAD] No connection";
  }

  size_t totalBytes = WAV_HEADER_SIZE + DATA_SIZE;
  size_t base64Len = 4 * ((totalBytes + 2) / 3);

  String jsonPrefix = "{\"contents\":[{\"parts\":[{\"text\":\"Listen to the audio, detect the language spoken, and reply in that SAME language in at most 12 words using ONLY basic unaccented ASCII characters (no accents, no tildes, no special symbols). ALWAYS start with one tag: [HAPPY], [SURPRISED], [SAD] or [ANGRY].\"},{\"inlineData\":{\"mimeType\":\"audio/wav\",\"data\":\"";
  String jsonSuffix = "\"}}]}]}";

  size_t contentLength = jsonPrefix.length() + base64Len + jsonSuffix.length();
  String url = "/v1beta/models/gemini-3.5-flash-lite:generateContent?key=" + String(apiKey);

  client.print("POST " + url + " HTTP/1.1\r\n");
  client.print("Host: " + String(host) + "\r\n");
  client.print("Content-Type: application/json\r\n");
  client.print("Content-Length: " + String(contentLength) + "\r\n");
  client.print("Connection: close\r\n\r\n");

  client.print(jsonPrefix);

  char b64Chunk[684];
  size_t offset = 0;
  while (offset < totalBytes) {
    size_t chunkBytes = min((size_t)510, totalBytes - offset);
    size_t encodedLen = encodeBase64(wavBuffer + offset, chunkBytes, b64Chunk);
    size_t written = client.write((const uint8_t*)b64Chunk, encodedLen);
    if (written == 0) {
      client.stop();
      return "[SAD] Send error";
    }
    offset += chunkBytes;
    delay(4);
  }

  client.print(jsonSuffix);

  unsigned long timeout = millis();
  int thinkStep = 0;
  while (!client.available()) {
    int pos = (int)(sin(thinkStep * 0.25) * 18);
    drawEmotion("THINKING", pos, false);
    thinkStep++;

    if (millis() - timeout > 35000) {
      client.stop();
      return "[SAD] Request timed out";
    }
    delay(35);
  }

  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r") break;
  }

  String payload = "";
  timeout = millis();
  while ((client.connected() || client.available()) && (millis() - timeout < 5000)) {
    while (client.available()) {
      char c = client.read();
      payload += c;
      timeout = millis();
    }
  }
  client.stop();

  int firstBrace = payload.indexOf('{');
  int lastBrace = payload.lastIndexOf('}');
  if (firstBrace != -1 && lastBrace > firstBrace) {
    payload = payload.substring(firstBrace, lastBrace + 1);
  }

  DynamicJsonDocument responseDoc(3072);
  if (deserializeJson(responseDoc, payload) || responseDoc.containsKey("error")) {
    return "[SAD] Try again";
  }

  const char* text = responseDoc["candidates"][0]["content"]["parts"][0]["text"];
  return text ? String(text) : "[SAD] Did not catch that";
}

void parseAndDisplay(String fullText) {
  if (fullText.length() == 0) return;

  fullText.trim();
  int startIdx = fullText.indexOf('[');
  int endIdx = fullText.indexOf(']');

  if (startIdx != -1 && endIdx != -1 && endIdx > startIdx) {
    String emotion = fullText.substring(startIdx + 1, endIdx);
    String message = fullText.substring(endIdx + 1);
    message.trim();

    currentEmotion = emotion;
    drawEmotion(currentEmotion, 0, true);
    delay(80);
    drawEmotion(currentEmotion, 0, false);

    playEmotionSound(emotion);
    showText(message);
  } else {
    currentEmotion = "HAPPY";
    drawEmotion(currentEmotion);
    playEmotionSound("HAPPY");
    showText(fullText);
  }
}

void drawEmotion(String emotion, int offsetX, bool blink) {
  faceSprite.fillSprite(0);

  uint16_t activeColor = TFT_CYAN;
  if (emotion == "ASLEEP") activeColor = TFT_DARKGREY;
  else if (emotion == "ANGRY") activeColor = TFT_RED;
  else if (emotion == "SAD") activeColor = TFT_BLUE;
  else if (emotion == "SURPRISED") activeColor = TFT_YELLOW;
  else if (emotion == "LISTENING") activeColor = TFT_GREEN;
  else if (emotion == "THINKING") activeColor = TFT_ORANGE;

  if (emotion == "ASLEEP" || blink) {
    faceSprite.fillRoundRect(65 + offsetX, 82, 55, 8, 4, 1);
    faceSprite.fillRoundRect(200 + offsetX, 82, 55, 8, 4, 1);

    if (emotion == "ASLEEP") {
      faceSprite.setTextColor(1, 0);
      faceSprite.setTextSize(2);
      faceSprite.setCursor(265, 35);
      faceSprite.print("z");
      faceSprite.setTextSize(3);
      faceSprite.setCursor(282, 18);
      faceSprite.print("Z");
    }
    faceSprite.setBitmapColor(activeColor, TFT_BLACK);
    faceSprite.pushSprite(0, 0);
    return;
  }

  if (emotion == "HAPPY") {
    faceSprite.fillRoundRect(65 + offsetX, 50, 55, 65, 22, 1);
    faceSprite.fillRoundRect(200 + offsetX, 50, 55, 65, 22, 1);
    faceSprite.fillCircle(92 + offsetX, 110, 34, 0);
    faceSprite.fillCircle(227 + offsetX, 110, 34, 0);
  } 
  else if (emotion == "SURPRISED") {
    faceSprite.fillCircle(92 + offsetX, 85, 36, 1);
    faceSprite.fillCircle(227 + offsetX, 85, 36, 1);
    faceSprite.fillCircle(92 + (int)(offsetX * 1.3), 85, 14, 0);
    faceSprite.fillCircle(227 + (int)(offsetX * 1.3), 85, 14, 0);
  } 
  else if (emotion == "SAD") {
    faceSprite.fillRoundRect(65 + offsetX, 65, 55, 45, 15, 1);
    faceSprite.fillRoundRect(200 + offsetX, 65, 55, 45, 15, 1);
    faceSprite.fillTriangle(55 + offsetX, 45, 125 + offsetX, 65, 125 + offsetX, 45, 0);
    faceSprite.fillTriangle(265 + offsetX, 45, 195 + offsetX, 65, 195 + offsetX, 45, 0);
  } 
  else if (emotion == "ANGRY") {
    faceSprite.fillRoundRect(65 + offsetX, 60, 55, 50, 10, 1);
    faceSprite.fillRoundRect(200 + offsetX, 60, 55, 50, 10, 1);
    faceSprite.fillTriangle(60 + offsetX, 50, 125 + offsetX, 80, 125 + offsetX, 50, 0);
    faceSprite.fillTriangle(260 + offsetX, 50, 195 + offsetX, 80, 195 + offsetX, 50, 0);
  } 
  else if (emotion == "LISTENING") {
    faceSprite.fillCircle(92, 85, 28, 1);
    faceSprite.fillCircle(227, 85, 28, 1);
    faceSprite.drawCircle(92, 85, 38, 1);
    faceSprite.drawCircle(227, 85, 38, 1);
  } 
  else {
    faceSprite.fillRoundRect(65 + offsetX, 55, 55, 40, 12, 1);
    faceSprite.fillRoundRect(200 + offsetX, 75, 55, 22, 10, 1);
  }

  faceSprite.setBitmapColor(activeColor, TFT_BLACK);
  faceSprite.pushSprite(0, 0);
}

void playEmotionSound(String emotion) {
  if (emotion == "HAPPY") {
    tone(WIO_BUZZER, 880, 90); delay(100);
    tone(WIO_BUZZER, 1175, 90); delay(100);
    tone(WIO_BUZZER, 1568, 160);
  } 
  else if (emotion == "SURPRISED") {
    for (int f = 500; f <= 1500; f += 200) {
      tone(WIO_BUZZER, f, 35); delay(40);
    }
  } 
  else if (emotion == "SAD") {
    tone(WIO_BUZZER, 440, 180); delay(200);
    tone(WIO_BUZZER, 349, 200); delay(220);
    tone(WIO_BUZZER, 293, 350);
  } 
  else if (emotion == "ANGRY") {
    tone(WIO_BUZZER, 180, 120); delay(140);
    tone(WIO_BUZZER, 150, 220);
  } 
  else {
    tone(WIO_BUZZER, 659, 60); delay(80);
    tone(WIO_BUZZER, 587, 60);
  }
}

void showText(String text) {
  tft.fillRect(0, 165, 320, 75, TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 175);
  tft.println(text);
}