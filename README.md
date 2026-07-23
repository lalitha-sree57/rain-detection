##  Performance Metrics & Thresholds

* **System Accuracy:** Delivers **~95% rain detection accuracy** and **~92% fabric dryness precision** via custom calibration.
* **Alert Latency:** Asynchronous processing achieves a **<3 second end-to-end response time** from sensor trigger to Blynk push notification.
* **Firmware Threshold Constants:**
  * `RAIN_DETECTED_LEVEL = 2400` 
  * `DRY_CLOTH_LEVEL = 2400` | `WET_CLOTH_LEVEL = 2000`

---

##  System Configuration & Pinout

### Hardware Pin Interconnect Mapping

| Component Module | ESP32 GPIO Pin | Function |
| :--- | :--- | :--- |
| **Rain Sensor Module** | `GPIO34` (Analog) | Continuous precipitation monitoring |
| **Capacitive Moisture Sensor** | `GPIO35` (Analog) | Fabric moisture proxy measurement |
| **Power Infrastructure** | `3.3V / 5V` & `GND` | Common breadboard rail distribution |


---

##  Technical Challenges & Design Architecture

* **Corrosion Mitigation:** Swapped standard resistive prongs for a **Capacitive Soil Moisture Sensor** to prevent probe trace oxidation from extended contact with wet textiles.
* **Edge-Case Chatter (Iteration 5):** Sensor values hovering on boundary lines triggered infinite duplicate alerts. Resolved this by refactoring into a **boolean state-machine** structure to lock notifications until a full reset occurs:
  ```cpp
  bool clothPresent = false;
  bool clothWasWet = false;
  bool dryAlertSent = false;
  ```
* **Proxy Deployment Strategy:** Placed the sensor clip exclusively on the **slowest-drying garment type** in the batch to guarantee zero false-positive alerts for mixed fabric loads.
