/*
   SNAKE HISS DETECTOR - FINAL VIVA VERSION (FFT + Wi-Fi UDP Broadcast)
   Sensors: MAX9814 Mic (D35), Buzzer (D26), Red LED (D4), Green LED (D2)
   Logic: Fast Fourier Transform with Sustained Signal Verification
*/

#include "arduinoFFT.h" // Remember: Must be version 1.5.x!
#include <WiFi.h>
#include <WiFiUdp.h>

// --- NETWORK SETTINGS (FILL THESE IN!) ---
const char* ssid = "Ultra 50";
const char* password = "14411441";

// THE MAGIC BROADCAST IP: Shouts to every device on the network
const char* targetIP = "255.255.255.255"; 
const int udpPort = 5005;             

WiFiUDP udp;

// --- PINS ---
#define MIC_PIN 35        
#define GREEN_LED_PIN 2   
#define RED_LED_PIN 4     
#define BUZZER_PIN 26     

// --- FFT & TUNING ---
const uint16_t samples = 256; 
const double samplingFrequency = 16000; 
const unsigned long sampleInterval = 1000000 / samplingFrequency; 

double minimumVolume = 60000.0;    // Tuned for your room
double noiseMultiplier = 2.0;      // Hiss must be 2x louder than background noise

int hissCounter = 0;               // Debounce counter
const int requiredHisses = 3;      

double vReal[samples];
double vImag[samples];
arduinoFFT FFT = arduinoFFT(vReal, vImag, samples, samplingFrequency);

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(MIC_PIN, INPUT); 

  digitalWrite(RED_LED_PIN, HIGH); // Turn red ON while connecting

  // CONNECT TO WI-FI
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nWi-Fi Connected!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());

  digitalWrite(GREEN_LED_PIN, HIGH); 
  digitalWrite(RED_LED_PIN, LOW);
  
  // Startup Beep 
  digitalWrite(BUZZER_PIN, HIGH);
  delay(100);
  digitalWrite(BUZZER_PIN, LOW);
}

void loop() {
  for (int i = 0; i < samples; i++) {
    unsigned long startMicroseconds = micros();
    vReal[i] = analogRead(MIC_PIN);
    vImag[i] = 0; 
    while (micros() - startMicroseconds < sampleInterval);
  }

  FFT.DCRemoval();
  FFT.Windowing(FFT_WIN_TYP_HAMMING, FFT_FORWARD);
  FFT.Compute(FFT_FORWARD);
  FFT.ComplexToMagnitude();

  double noiseBandEnergy = 0; 
  double hissBandEnergy = 0;  

  for (int i = 2; i < (samples / 2); i++) { 
    double currentFreq = (i * 1.0 * samplingFrequency) / samples;
    if (currentFreq > 100 && currentFreq < 2000) {
      noiseBandEnergy += vReal[i];
    }
    else if (currentFreq > 4000 && currentFreq < 8000) {
      hissBandEnergy += vReal[i];
    }
  }

  if (hissBandEnergy > minimumVolume && hissBandEnergy > (noiseBandEnergy * noiseMultiplier)) {
    hissCounter++; 
    if (hissCounter >= requiredHisses) {
      triggerAlarm();
      hissCounter = 0; 
    }
  } else {
    hissCounter = 0; 
  }
}

// --- WIRELESS ALARM TRIGGER ---
void triggerAlarm() {
  Serial.println("Hiss detected! Broadcasting UDP Packet...");
  
  // Broadcast the packet across the entire Wi-Fi network
  udp.beginPacket(targetIP, udpPort);
  udp.printf("SNAKE_HISS_DETECTED");
  udp.endPacket();
  
  // Hardware Alerts
  digitalWrite(RED_LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(150); 
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  delay(500); 
}