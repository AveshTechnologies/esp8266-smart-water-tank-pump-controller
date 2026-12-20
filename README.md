# ESP8266 IoT Smart Water Tank Level Monitor & Auto Pump Controller

Starter firmware and waterproof wiring guide for an **Indian rooftop water tank automation system** using **NodeMCU ESP8266**, **JSN-SR04T waterproof ultrasonic sensor**, a **30A (1HP motor-rated) opto-isolated relay**, and dry-run protection.

- **Full Hardware Kit & Viva Pack:** https://aveshtech.in/projects/iot-smart-water-tank-level-pump-controller/
- **Kit Options:** Complete DIY Kit (₹4,049) or Fully Assembled & Bench-Tested (+₹899 → ₹4,948)

---

## Verified Bill of Materials (BOM)

| Qty | Component | Specification |
| :---: | :--- | :--- |
| 1 | NodeMCU ESP8266 | Wi-Fi microcontroller board |
| 1 | JSN-SR04T Waterproof Ultrasonic Sensor | Sealed IP66 transducer with 2.5m cable (blind zone ~22cm) |
| 1 | 30A Opto-Isolated Relay Module | Rated for 1HP single-phase motor / starter coil |
| 1 | 5V 1A Power Supply + Dry-Run Probe | Regulated logic power + inlet flow/dry-run guard |

## Pinout Map (NodeMCU ESP8266)

| Signal | NodeMCU Label | GPIO | Notes |
| :--- | :--- | :---: | :--- |
| JSN-SR04T `TRIG` | `D5` | `GPIO 14` | Ultrasonic trigger |
| JSN-SR04T `ECHO` | `D6` | `GPIO 12` | Use 1kΩ/2kΩ voltage divider if sensor runs on 5V |
| 30A Pump Relay `IN` | `D1` | `GPIO 5` | Safe boot pin |
| Dry-Run Sensor | `D2` | `GPIO 4` | `INPUT_PULLUP` |

> **JSN-SR04T Mounting Tip:** Always mount the transducer at least **25 cm above maximum water level** because JSN-SR04T has an acoustic blind zone of ~20–22 cm.

---

## About Avesh Technologies

Built and bench-tested at **Avesh Technologies** (Mohali / Chandigarh, India) — maker workshop & engineering lab crafting 3D shadow projection lamps, custom 3D printed enclosures & decor, and 173+ ESP32, Arduino, ESP8266 & Raspberry Pi IoT hardware kits.

- **Official Store:** https://aveshtech.in
- **173+ IoT & Robotics Projects Hub:** https://aveshtech.in/projects/
- **Custom 3D Printing Quote Engine:** https://aveshtech.in/custom-3d-printing
- **YouTube Demos & Bench Tests:** https://www.youtube.com/@AveshTechnologies
- **LinkedIn:** https://www.linkedin.com/company/aveshtech-in/
- **Instagram:** https://www.instagram.com/aveshtech.in_/
- **Engineering Support:** support@aveshtech.in | WhatsApp: https://wa.me/917988456595
