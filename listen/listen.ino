
#include "arduinoFFT.h"

// --- PINS ---
#define MIC_PIN 35        
#define GREEN_LED_PIN 2   
#define RED_LED_PIN 4     
#define BUZZER_PIN 26     

// --- FFT SETTINGS ---
const uint16_t samples = 256; // Must be a power of 2
const double samplingFrequency = 16000; // 16kHz is perfect for hisses
const unsigned long sampleInterval = 1000000 / samplingFrequency; // in microseconds

// --- TUNING PARAMETERS (Adjust these 3 numbers!) ---
double minimumVolume = 1000.0;    // How loud the hiss needs to be to wake up the system
double noiseMultiplier = 1.5;     // Hiss energy must be 1.5x louder than background noise
// ---------------------------------------------------

double vReal[samples];
double vImag[samples];
arduinoFFT FFT = arduinoFFT(vReal, vImag, samples, samplingFrequency);

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(MIC_PIN, INPUT); 

  digitalWrite(GREEN_LED_PIN, HIGH); 
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  
  // Startup Beep
  digitalWrite(RED_LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(100);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  
  Serial.println("FFT System Ready.");
}

void loop() {
  // 1. SAMPLE THE AUDIO
  for (int i = 0; i < samples; i++) {
    unsigned long startMicroseconds = micros();
    
    vReal[i] = analogRead(MIC_PIN);
    vImag[i] = 0; // Imaginary part is always 0 for audio
    
    while (micros() - startMicroseconds < sampleInterval);
  }

  // 2. RUN THE MATH (Remove DC offset, apply window, compute FFT)
  FFT.DCRemoval();
  FFT.Windowing(FFT_WIN_TYP_HAMMING, FFT_FORWARD);
  FFT.Compute(FFT_FORWARD);
  FFT.ComplexToMagnitude();

  // 3. ANALYZE THE FREQUENCY BANDS
  double noiseBandEnergy = 0; // Low frequency (Wind, Talking, Footsteps)
  double hissBandEnergy = 0;  // High frequency (Snake Hiss)

  // Each "bin" (i) represents about 62.5 Hz (16000 / 256)
  for (int i = 2; i < (samples / 2); i++) { 
    double currentFreq = (i * 1.0 * samplingFrequency) / samples;
    
    // Sum energy between 100 Hz and 2,000 Hz (Background Noise)
    if (currentFreq > 100 && currentFreq < 2000) {
      noiseBandEnergy += vReal[i];
    }
    // Sum energy between 4,000 Hz and 8,000 Hz (Snake Hiss)
    else if (currentFreq > 4000 && currentFreq < 8000) {
      hissBandEnergy += vReal[i];
    }
  }

  // 4. THE LOGIC (Uncomment the print lines below to calibrate!)
  
  // Serial.print("NoiseEnergy:"); Serial.print(noiseBandEnergy);
  // Serial.print(" HissEnergy:"); Serial.println(hissBandEnergy);

  // TRIGGER: Is it loud enough overall? AND is the high-pitch energy dominating the low-pitch energy?
  if (hissBandEnergy > minimumVolume && hissBandEnergy > (noiseBandEnergy * noiseMultiplier)) {
    triggerAlarm();
  }
}

void triggerAlarm() {
  Serial.println("SNAKE_HISS_DETECTED"); 
  digitalWrite(RED_LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(150); 
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  delay(500); // Prevent spamming
}