# SafeField-Intelligence 🛡️🌾

An AI-powered edge monitoring system designed to keep agricultural field workers safe. SafeField-Intelligence combines computer vision and IoT hardware to autonomously detect life-threatening emergencies and route instant alerts.

## What It Does

* **Wildlife Intrusion (Snake Detection):** Uses a custom YOLOv8 vision model to spot snakes in complex outdoor environments.
* **Medical Emergency (Fall Detection):** Utilizes MediaPipe pose estimation to track worker posture, identifying sudden falls or prolonged periods of unconsciousness.
* **IoT Acoustic Sensing:** An independent ESP32 edge node listens for the 4kHz–8kHz frequency footprint of a snake hiss and broadcasts alerts wirelessly over a UDP network.
* **Emergency Alerting:** Triggers local hardware buzzers and uses the Twilio API to dispatch automated SMS and voice calls to emergency contacts.

## The Tech Stack

* **Hardware:** ESP32 Microcontroller, MAX9814 Microphone
* **Backend & AI:** Python, OpenCV, YOLOv8 (`yolov8n.pt`), MediaPipe
* **Frontend UI:** Node.js, React/Next.js
* **Networking:** Universal IP-agnostic UDP Broadcast (`255.255.255.255:5005`)

## File Overview

* **`main.py`**: The central gateway. This runs the video feed, processes the AI vision logic, and listens for incoming UDP hardware alerts.
* **`yolov8n.pt`**: The deep learning weights used for visual threat detection.
* **`test_*.py`**: Isolated debugging scripts (e.g., `test_fall.py`, `test_twilio.py`, `test_snake_only.py`) used to verify individual modules before running the main integration.
* **`requirements.txt`**: The Python dependencies required for the backend.
* **`package.json`**: The Node.js dependencies required for the dashboard.

## How to Run

**1. Start the Python AI Gateway**
Ensure you have Python installed, then set up the backend:

```bash
pip install -r requirements.txt
python main.py

```

*(Note: To enable external SMS alerts, you will need to add your own Twilio credentials to the environment variables).*

**2. Start the Real-Time Dashboard**
Open a new terminal window to launch the UI:

```bash
npm install
npm run dev

```

Navigate to `http://localhost:3000` to view the live dashboard.

---

*Developed by Sasaank Dake & Team*
