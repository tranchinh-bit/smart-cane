# Smart Cane for Visually Impaired Users

ESP32-based smart cane with:

- VL53 ToF + JSN-SR04T ultrasonic for obstacle / step detection
- ICM20948 IMU for tilt / step-down detection
- NEO-6M GPS for location and SOS
- SIM A7680C LTE modem for SOS SMS / data
- DRV2605L haptics + audio buzzer feedback
- BLE connection to a Flutter mobile app

## Firmware

Based on ESP-IDF + NimBLE:

- `firmware/esp32/main/app_main.c` – app entry, tasks init
- `drivers/` – hardware drivers
- `core/` – fusion & hazard detection, UI, SOS
- `ble/` – BLE GATT service for mobile app

## Mobile App

Flutter app:

- Connect to cane via BLE
- Show hazard status
- Show last known GPS on map

See `mobile/smart_cane_app/README` in future for more details.

## Build

### Firmware

```bash
cd firmware/esp32
idf.py set-target esp32
idf.py build
idf.py flash monitor
cd mobile/smart_cane_app
flutter pub get
flutter run

---

## 📁 smart-cane/LICENSE

```text
MIT License

Copyright (c) 2025 Smart Cane

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

[... rút ngắn cho gọn, khi dùng thực tế bạn có thể dán full MIT text ...]
