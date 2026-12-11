# ESP32 Energy Monitoring with PZEM-004T / ACS712, InfluxDB and Grafana

Measure electrical parameters with a PZEM-004T module or demonstrate current sensing with an ACS712, publish readings from an ESP32 and visualize time-series data.

**Difficulty:** Intermediate · **Estimated build time:** 5–8 hours

> **Critical electrical safety:** PZEM-004T variants may connect directly to hazardous AC mains. Do not assemble or probe mains circuits as an undergraduate breadboard exercise. Use a commercially enclosed, correctly rated meter module installed by a qualified electrician, or begin with the isolated low-voltage ACS712 demonstration. Never touch exposed mains terminals. The ACS712 is not automatically a safe mains isolation system; use only within its datasheet ratings and an appropriately protected test setup.

## 1. What you will learn
- Understand voltage, current, active power, energy and sampling.
- Read a PZEM module over UART or an ACS712 analogue output.
- Publish telemetry from ESP32 to an HTTP time-series endpoint.
- Store timestamped measurements in InfluxDB and build Grafana panels.
- Generate mock telemetry when hardware is unavailable.

## 2. Prerequisites
- Basic C/C++, Python and electrical measurement concepts.
- ESP32 Arduino core, Arduino IDE or PlatformIO.
- Docker Desktop (or separately installed InfluxDB 2.x and Grafana).
- Familiarity with IP addresses, HTTP and time-series databases.

## 3. Parts required

| Component | Qty | Purpose | Approx. cost (INR) | Where to buy |
|---|---:|---|---:|---|
| ESP32 DevKit V1 (classic ESP32-WROOM-32) | 1 | Wi-Fi telemetry controller | ₹450–700 | [Add supplier link] |
| PZEM-004T v3.0 enclosed/isolated kit **or** ACS712 module | 1 | Electrical measurement | ₹350–900 / ₹100–250 | [Add supplier link] |
| Suitable low-voltage isolated test source and load | 1 | Safe current demonstration | ₹200–500 | [Add supplier link] |
| USB data cable | 1 | Programming | ₹100–200 | [Add supplier link] |
| Jumper wires / terminal enclosure | 1 set | Low-voltage connections | ₹150–300 | [Add supplier link] |

Prices are indicative only. PZEM variants and ACS712 current ranges differ; check exact datasheets and local safety requirements.

## 4. Introduction and theory

Electrical power for a single-phase AC load is not always simply voltage multiplied by current: power factor matters. A suitable PZEM module can report voltage, current, active power, energy, frequency and power factor. The ACS712 is a Hall-effect current sensor that produces an analogue voltage related to current; additional circuitry and sampling are needed to estimate RMS current and power. Do not claim revenue-grade accuracy from a hobby sensor.

The ESP32 sends timestamped measurements to InfluxDB. Grafana queries InfluxDB and plots trends.

```mermaid
flowchart LR
 S[PZEM or ACS712 sensor] --> ESP[ESP32]
 ESP -->|HTTP line protocol| I[(InfluxDB)]
 I --> G[Grafana dashboard]
 SIM[Python mock generator] --> I
```

**Figure 1.** Measurement and time-series data path.

## 5. Circuit diagram and wiring

Two mutually exclusive sensor paths are documented. Use only the one matching the module you physically own.

### Option A: PZEM-004T v3.0 UART (only using a professionally enclosed, safely installed module)

| PZEM TTL pin | ESP32 connection |
|---|---|
| TX | GPIO16 (ESP32 UART2 RX) |
| RX | GPIO17 (ESP32 UART2 TX) |
| GND | ESP32 GND, only on the low-voltage TTL interface as specified by the module |
| VCC | Per exact PZEM board version; do not assume 3.3 V or 5 V compatibility |

### Option B: ACS712 low-voltage demonstration

| ACS712 pin | ESP32 connection |
|---|---|
| OUT | GPIO34 (ADC1 input) through suitable scaling if needed |
| VCC | Per sensor breakout datasheet; many boards require 5 V |
| GND | ESP32 GND for non-isolated low-voltage signal reference |

GPIO34 is input-only and on ADC1, which can be used while Wi-Fi is active. Classic ESP32 ADC2 pins are shared with Wi-Fi and should be avoided for Wi-Fi telemetry analogue input. GPIO16/17 are commonly available UART2 pins on classic ESP32-WROOM boards, but verify your exact board/module variant and any PSRAM conflicts.

**Safety note:** ESP32 ADC inputs are not 5 V tolerant. Scale the ACS712 output into the ESP32 ADC's permitted range using a properly designed circuit. Check the sensor's offset and sensitivity. Do not connect mains voltage to a breadboard or expose PZEM terminals. A PZEM module's TTL interface does not make its measurement side safe to touch.

```mermaid
flowchart LR
 subgraph ESP32[ESP32 DevKit]
  RX[GPIO16 RX2]
  TX[GPIO17 TX2]
  A[GPIO34 ADC1]
  G[GND]
 end
 subgraph Sensor[Choose one sensor path]
  P[PZEM TTL TX/RX/GND]
  C[ACS712 OUT/VCC/GND]
 end
 P -->|TX to RX2; RX to TX2| RX
 C -->|scaled analogue signal| A
 G --- P
 G --- C
```

**Figure 2.** Alternative low-voltage signal connections. Do not wire both sensor paths simultaneously unless your design explicitly supports both.

## 6. Software setup

1. Install Arduino IDE 2.x and Espressif ESP32 board support using the official [Arduino-ESP32 guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html).
2. For PZEM path, install **PZEM004Tv30 1.1.2** (library by Jakub Mandula) and use the UART wiring above. Verify API compatibility with the installed release.
3. For ACS712 path, the supplied example reads raw ADC values and includes calibration placeholders; no unverified third-party sensor library is required.
4. Install Python 3.10+ and run `pip install -r software/requirements.txt`.
5. Install Docker Desktop, then from this folder run `docker compose up -d`.
6. Open InfluxDB at `http://localhost:8086` and complete first-run setup. Create an organization, bucket and token. Put the token in a local `.env` file; do not commit secrets.
7. Open Grafana at `http://localhost:3000`, add InfluxDB as a data source and configure the Flux query shown in `software/grafana-query.md`.

The PlatformIO environment pins the ESP32 platform and PZEM library version. The `wokwi.toml`/Wokwi circuit is not supplied for this project; use the mock InfluxDB publisher to practise the data pipeline without hardware. These dependencies and dashboards are not represented as hardware-verified; resolve and compile them on your lab computer before class.

## 7. Step-by-step build procedure

1. **Goal: choose a sensor path.** Identify PZEM version or ACS712 range from its marking and datasheet. **Action:** select Option A or B. **Expected result:** one documented sensor interface. **Check yourself:** can you identify its supply voltage and output limits?
2. **Goal: start the data stack.** Run `docker compose up -d`. **Expected result:** InfluxDB and Grafana containers start. **Check yourself:** can you open both local web interfaces?
3. **Goal: create credentials.** Create InfluxDB organization/bucket/token. **Action:** place values in `.env`. **Expected result:** no secrets in source control. **Check yourself:** is `.env` ignored by Git?
4. **Goal: test without hardware.** Run `python software/mock_influx_publisher.py`. **Expected result:** simulated measurements appear in InfluxDB. **Check yourself:** can you query the `energy_lab` measurement?
5. **Goal: wire the low-voltage interface.** Follow only the selected sensor pin table. **Expected result:** ESP32-side signals remain within 3.3 V limits. **Check yourself:** have you checked ADC scaling and module pinout?
6. **Goal: upload firmware.** Configure Wi-Fi and InfluxDB endpoint, then upload. **Expected result:** serial output reports sensor readings or a clear sensor error. **Check yourself:** does the ESP32 have a valid LAN IP?
7. **Goal: visualize.** Add InfluxDB data source in Grafana and import/build panels. **Expected result:** time-series charts update. **Check yourself:** do timestamps and units match the sensor?

## 8. Full code

- ESP32 firmware: [`firmware/energy_monitor_pzem.ino`](firmware/energy_monitor_pzem.ino) (PZEM UART example).
- ACS712 ADC example: [`firmware/energy_monitor_acs712.ino`](firmware/energy_monitor_acs712.ino).
- Mock publisher: [`software/mock_influx_publisher.py`](software/mock_influx_publisher.py).

### How the code works
- PZEM firmware requests measurements from the module over UART and validates that readings are available.
- ACS712 firmware samples GPIO34 (ADC1), subtracts a calibrated zero-current offset and applies a sensitivity value. The supplied ACS712 sketch is a serial-only low-voltage sampling example; it does not yet write its readings to InfluxDB. Extend it as an exercise after validating calibration and ADC scaling. This is a teaching baseline, not a calibrated meter.
- Both paths serialize fields into InfluxDB line protocol and send HTTP POST requests to the InfluxDB write endpoint.
- The mock generator produces plausible varying values for dashboard practice; mock data is clearly labelled `source=mock`.

## 9. Demonstration

Example output (illustrative format; values are not benchmark claims):

```text
Energy monitor boot
WiFi connected: 192.168.1.xxx
Sensor path: PZEM UART
V=230.1 V, I=0.42 A, P=82.4 W, E=0.015 kWh
InfluxDB write: HTTP 204
```

Grafana dashboard suggestions:
- Voltage (V) time series.
- Current (A) time series.
- Active power (W) time series.
- Accumulated energy (kWh) stat/time series.
- Sensor source and data-quality status.

Screenshot placeholders: `images/serial-monitor.png`, `images/influxdb-data.png`, `images/grafana-dashboard.png`, `images/safe-bench-setup.png`.

## 10. Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| PZEM returns no values | RX/TX swapped, wrong baud/API, wrong module version | Verify version and UART wiring; consult module/library docs |
| ACS712 reading fluctuates | Noise, poor calibration, incorrect sampling | Average samples, calibrate zero offset, use suitable filtering |
| ESP32 ADC always saturated | Input exceeds ADC range | Stop test; redesign safe scaling to stay within 3.3 V limits |
| HTTP 401/403 | Invalid InfluxDB token or permissions | Create a write token with correct bucket/org access |
| HTTP 404 | Incorrect bucket/org/write URL | Verify InfluxDB v2 API path and names |
| Grafana panel empty | Wrong measurement/field/time range | Check InfluxDB query and dashboard time window |
| Wi-Fi fails when using ADC2 | ADC2/Wi-Fi resource conflict | Use ADC1 pin such as GPIO34 on classic ESP32 |

## 11. Practice exercises

- **Easy:** (1) Change the sampling interval. (2) Add a dashboard panel for current. (3) Display sensor source (`mock`, `pzem`, or `acs712`).
- **Medium:** (1) Calculate apparent power and discuss power factor. (2) Add a daily energy aggregation query. (3) Add sensor-disconnect detection.
- **Challenge:** (1) Compare ACS712 estimates against a calibrated reference instrument. (2) Add MQTT telemetry alongside InfluxDB. (3) Implement anomaly alerts when power exceeds a configurable threshold.

Hints are in [`exercises/answer-hints.md`](exercises/answer-hints.md).

## 12. Viva / quiz questions with answers

1. **What is active power?** The rate of energy transfer doing useful work, measured in watts.
2. **What is energy?** Power integrated over time, commonly measured in Wh or kWh.
3. **What is power factor?** The ratio of real power to apparent power in AC circuits.
4. **How does a Hall sensor measure current?** It senses the magnetic field produced by current.
5. **What does PZEM provide?** Depending on model, electrical measurements such as voltage, current, power and energy.
6. **What is a time-series database?** A database optimized for timestamped measurements.
7. **Why use InfluxDB?** It stores and queries time-stamped sensor data efficiently.
8. **What is Grafana?** A dashboard and visualization platform.
9. **Why use GPIO34 for ADC?** It is an ADC1 input on classic ESP32 and avoids ADC2/Wi-Fi sharing.
10. **Why is an ESP32 ADC not directly connected to a 5 V output?** ESP32 GPIO/ADC pins are not 5 V tolerant and can be damaged.

## 13. Extensions / future work
- Add MQTT transport and a store-and-forward buffer during network outages.
- Add tariff-aware daily/monthly cost estimates.
- Add load classification and demand forecasting.
- Add alerts for overcurrent and unusual energy consumption.
- Compare hobby sensor estimates against a calibrated reference instrument.

## 14. References
- [Espressif ESP32 documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- [PZEM004Tv30 library](https://github.com/mandulaj/PZEM-004T-v30)
- [Allegro ACS712 datasheet](https://www.allegromicro.com/en/products/sense/current-sensor-ics/integrated-current-sensors/acs712)
- [InfluxDB documentation](https://docs.influxdata.com/influxdb/v2/)
- [Grafana documentation](https://grafana.com/docs/grafana/latest/)

## 15. License and author
MIT License. Author: **bpn80**. Educational prototype only. No measured accuracy or performance is claimed; validate against calibrated instruments before using results for decisions.

## Diagram index
- Figure 1: Measurement data path (Mermaid above).
- Figure 2: Alternative sensor wiring (Mermaid above).
- Figure 3: Firmware flow (`docs/diagrams/firmware-flow.mmd`).
- Figure 4: HTTP write sequence (`docs/diagrams/http-sequence.mmd`).
- Figure 5: Network topology (`docs/diagrams/network-topology.mmd`).
- Figure 6: Data flow (`docs/diagrams/data-flow.mmd`).
