# Grafana Flux query starter

Configure an InfluxDB 2.x data source with your URL, organization and token. Example Flux query for a voltage panel:

```flux
from(bucket: "energy_lab")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) => r._measurement == "energy_lab")
  |> filter(fn: (r) => r._field == "voltage")
  |> aggregateWindow(every: v.windowPeriod, fn: mean, createEmpty: false)
  |> yield(name: "mean")
```

Duplicate the panel and change `_field` to `current`, `power`, or `energy_kwh`. Use units V, A, W and kWh respectively. Add `source` as a legend/filter to distinguish simulated and sensor data.
