# 🔌 Pin Connections

## 📡 Transmitter (TX - ESP32)

### LED
- LED Anode (+) → GPIO 23  
- LED Cathode (−) → GND (via ~220Ω resistor)

### OLED (I2C)
- VCC → 3.3V  
- GND → GND  
- SDA → GPIO 21  
- SCL → GPIO 22  

---

## 📡 Receiver (RX - ESP32)

### LM358 Connections
- Pin 1 (Output) → GPIO 34 (ADC input)  
- Pin 2 (Inverting Input) → Pin 1 via 66kΩ resistor  
- Pin 3 (Non-inverting Input) → GND  
- Pin 4 → GND  
- Pin 8 → 3.3V  

### Feedback & Filtering
- 66kΩ resistor → between Pin 1 and Pin 2  
- 10nF capacitor → between Pin 1 and GND  

### Photodiode
- One terminal → Pin 1 (LM358 output node)  
- Other terminal → GND  

### OLED (I2C)
- VCC → 3.3V  
- GND → GND  
- SDA → GPIO 21  
- SCL → GPIO 22  

### Noise Injection Button
- One side → GPIO 4  
- Other side → GND  