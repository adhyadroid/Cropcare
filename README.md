# Cropcare
An Arduino-based smart irrigation system that monitors soil conditions, applies crop-specific moisture thresholds, and helps optimize water usage through data-driven irrigation decisions.
---

## The Problem Statement 

> *"Does this plant need water right now?"*

Many farmers still rely on experience, visual inspection, or fixed schedules to decide when crops should be watered. This can lead to over-irrigation, water wastage, and unhealthy crop growth.

CropCare addresses this challenge by monitoring soil moisture in real time and comparing it against crop-specific moisture requirements. The system then provides a simple irrigation recommendation, helping users make more informed watering decisions using actual soil conditions rather than guesswork.
---

##  Features

-  **Real-time soil moisture reading** via analog sensor
-  **Crop-specific thresholds** — Rice, Wheat, and Tomato have different water needs
-  **16×2 I2C LCD display** showing crop name, sensor value, and irrigation status
-  **Serial Monitor logging** for debugging and data tracking
-  **Fully offline** — works without internet in any field
-  **Modular, readable code** — easy to change crops or thresholds

---

##  Hardware Required

| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino Uno | 1 | Main microcontroller |
| Soil Moisture Sensor (Analog) | 1 | Measures soil moisture level |
| 16×2 I2C LCD (0x27) | 1 | Displays moisture status and recommendations |
| Jumper Wires | ~13 | Circuit connections |
| USB Type-B Cable | 1 | Power and code upload |

---

## System Workflow

1. The soil moisture sensor continuously measures soil moisture levels.
2. The Arduino Uno reads the sensor value through an analog input.
3. The system compares the reading against crop-specific moisture thresholds.
4. Based on the result, CropCare determines whether irrigation is required.
5. The recommendation and moisture status are displayed on the LCD.

---

### Crop Moisture Thresholds

| Crop | Threshold Value |
|------|------------------|
| Rice | 400 |
| Wheat | 550 |
| Tomato | 500 |

Threshold values were determined through experimental testing using dry and wet soil samples. These values can be adjusted to accommodate different soil types, environmental conditions, and sensor variations.

---

##  System Architecture

The code is modularized into four functions for clean separation of concerns:

```
readMoisture()      - Sensor reading
getThreshold()      - Crop-specific logic
displayData()       - LCD output
logToSerial()       - Debug / data logging
```

This makes it easy to:
- **Change crop** : Edit one variable, no rewrite needed
- **Change thresholds** : Edit one function
- **Add new crops** : Add one `if` condition

---

## Limitations

1. Single moisture sensor limits monitoring to a small area.
2. Threshold values may require recalibration for different soil types.
3. The current version provides recommendations only and does not automate irrigation.

---












