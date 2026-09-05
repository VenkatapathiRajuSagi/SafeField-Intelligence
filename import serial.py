import serial
import wave
import time

# --- SETTINGS ---
PORT = 'COM5'        # Change this to your ESP32's port
BAUD_RATE = 500000   # Must match the ESP32 code
SAMPLE_RATE = 16000  # 16 kHz
DURATION = 60         # How many seconds you want to record

def record_audio():
    try:
        esp = serial.Serial(PORT, BAUD_RATE)
        print(f"🎤 Connected to ESP32 on {PORT}")
        print(f"🔴 Recording for {DURATION} seconds... Make some noise!")
        
        frames = []
        start_time = time.time()
        
        # Keep reading bytes until the time is up
        while time.time() - start_time < DURATION:
            if esp.in_waiting > 0:
                # Read all available bytes and add to our list
                frames.append(esp.read(esp.in_waiting))
                
        print("⏹️ Recording finished. Disconnecting...")
        esp.close()
        
        # Combine all the byte chunks into one long string of bytes
        audio_data = b''.join(frames)
        
        # Save as a WAV file
        filename = "esp32_audio_test.wav"
        with wave.open(filename, "wb") as wf:
            wf.setnchannels(1)         # Mono audio
            wf.setsampwidth(1)         # 1 byte (8-bit) per sample
            wf.setframerate(SAMPLE_RATE)
            wf.writeframes(audio_data)
            
        print(f"✅ Saved successfully as {filename}!")
        print("You can now double-click the file to listen to it.")

    except Exception as e:
        print(f"Error: {e}. Make sure the Arduino IDE Serial Monitor is CLOSED!")

if __name__ == "__main__":
    record_audio()