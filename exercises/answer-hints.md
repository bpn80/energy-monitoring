# Exercise answer hints

- Easy 1: change the delay between measurements and compare database point density.
- Easy 2: duplicate the Grafana panel and filter `_field == "current"`.
- Easy 3: add a `source` tag and filter mock vs sensor records.
- Medium 1: apparent power is Vrms × Irms; compare with real power to discuss power factor.
- Medium 2: use `aggregateWindow` with a daily window and an appropriate sum/last-value strategy for cumulative energy.
- Medium 3: treat NaN, missing readings and stale timestamps as sensor faults.
- Challenge 1: use a calibrated reference instrument and report error over multiple operating points.
- Challenge 2: publish the same validated measurement record to MQTT and InfluxDB.
- Challenge 3: implement a threshold rule with hysteresis and a notification channel.
