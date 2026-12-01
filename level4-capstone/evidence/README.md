# Capstone evidence

Add genuine evidence after running the project on hardware.

1. Dashboard data: screenshot the browser showing a live light reading, device ID, sequence number and message count.
2. Reliability: screenshot Serial Monitor showing readings queued while Wi-Fi/MQTT is unavailable and buffered sequence numbers sent after reconnection.
3. Secrets handling: show that local secrets.h is ignored by Git; never screenshot or publish the actual password.

Suggested filenames:
- dashboard-live.png
- offline-reconnect.png
- gitignore-secrets.png

Do not add fabricated screenshots or claim hardware validation until these tests have actually been performed.
