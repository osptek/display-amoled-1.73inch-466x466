# Field watch / 466×466


An outdoor watch for the ESP32-S31 CO5300 QSPI AMOLED touch profile
(osptek 1.73-inch 466×466 panel, TE-synchronized), RGB565, octal PSRAM at
250 MHz and rotation 0. A 93-pixel clock leads the English type scale;
clock, heart-rate and battery bindings declare their numeric glyphs. Six full-screen PageFlow pages combine a retained vector dial and
seconds marker, a step-goal summary, notifications, a battery progress ring,
a route selector and a one-minute guided breathing session.


The route selector gives the map, distance and estimated walking time the
main visual area. Ridge, Coast and Forest use retained vector maps shared
with their detail views; selecting a route updates the selected map and summary.

## Controls

- Swipe horizontally between the dial, activity, notifications, charging,
  routes and breathing. The sequence wraps in both directions.
- **View trail** opens a Drawer with the ridge map and walk summary;
  **Done** closes it.
- **Read message** opens the contact invitation. **On my way** records a local
  reply and returns to the inbox.
- Tap the dial battery pill to open charging. **Undock** returns to the dial.
  The ring follows battery percentage without an ambient glow.
- Tap **Ridge**, **Coast** or **Forest** to select a route. The map, distance,
  estimated time and selected tab update together. **View route** opens the
  same map with the walk summary; **Done** returns to the selected route.
  Horizontal swipes navigate the full-screen pages, including over the map.
- On **One quiet minute**, **Start** begins six 4-second inhale / 6-second
  exhale cycles. The thin ring follows the current phase and a countdown gives
  its remaining seconds. **Pause / Resume** preserves progress. Leaving the
  page pauses the session; completion remains visible until **Again** is selected.

Time starts at 10:08. Activity, heart rate, weather and charging are simulated;
charging advances one percentage point per three seconds. UI events and timers
use `main/watch_ui.c`; page observation runs at 50 ms, separately from the
one-second model timer. Device and public PC backends use a monotonic clock
for the breathing session, so delayed callbacks catch up. Native scene checks
use deterministic scheduler time; the controller test injects explicit delays.

## Hardware

The board profile matches the osptek 1.73-inch AMOLED example
(`esp32s31-idf6_co5300-qspi-466x466_osptek-boot-anim_lvgl9-te`), with the
ESP-GSP runtime replacing LVGL:

- ESP32-S31 with 16 MB flash and octal PSRAM at 250 MHz (XIP from PSRAM)
- CO5300 QSPI AMOLED, 466×466 RGB565 with a 6-column X gap: SCK 8, D0 10,
  D1 12, D2 14, D3 16, CS 17, reset 19, TE 34; panel bus 50 MHz
- CST820 touch on I2C0: SDA 11, SCL 9, reset 13, interrupt 15

## Build

From this directory after exporting ESP-IDF:

```sh
idf.py set-target esp32s31 build
```


## PC preview

Install the matching `esp-gsp-tools` package, then run from the component root:

```sh
python3 tools/sim_bridge/run.py --project examples/scenarios/smartwatch/pc
```

The PC backend shares the application controller with the device.

## On-device capture timing

Build with `idf.py -D WATCH_DEMO_PROBE=ON build` to measure two complete page cycles
on the actual display. The `watch_probe` log reports the synchronous viewport
capture time, result, snapshot counts, decoded-cache usage and free heaps.
It also reports each preceding page interval's frame count, elapsed time,
average renderer busy time and cumulative render errors. Intervals include
page transitions; these are workload samples, not isolated effect benchmarks.
Keep the scene, compiler, optimization level and board configuration identical
when comparing builds. These timings cover page capture, not physical touch
latency or end-to-end frame rate. The probe returns to the dial and stops.
Build with `-D WATCH_DEMO_PROBE=OFF` for normal manual interaction.


Artwork sources are listed in [assets](scenes/assets/README.md) and
[route artwork](scenes/artwork/README.md).
The Activity page uses one dominant step count, a goal bar and separate active /
standing summaries. Notifications use a sender monogram and a high-contrast
message card; the reply view reuses retained contour/route artwork. All UI text
is English, with baked Ubuntu Regular/Light subsets. The map in
`scenes/artwork/ridge-route.svg` is illustrative demo artwork, not navigation data.
