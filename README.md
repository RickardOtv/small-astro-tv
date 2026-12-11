<h1 align="center">small-astro-tv</h1>

<p align="center">A commute clock for the GeekMagic SmallTV Pro: the time, the weather and
the next Västtrafik trip, with a pixel astronaut.</p>

<p align="center">
  <img src="docs/small-astro-tv/rain.png" alt="Home: time, weather, next trip and the astronaut, here with an umbrella in the rain" width="36%" />
</p>

<p align="center">
  <img src="docs/small-astro-tv/hours.png" alt="Hours: the next 8 hours of weather" width="19%" />
  <img src="docs/small-astro-tv/week.png" alt="Week: seven days of weather" width="19%" />
  <img src="docs/small-astro-tv/trips.png" alt="Trips: the next three trips" width="19%" />
  <img src="docs/small-astro-tv/plants.png" alt="Plants: a 2x2 grid of pot plants with watering status" width="19%" />
  <img src="docs/small-astro-tv/meeting.png" alt="In a meeting: red banner, camera on, until when, the astronaut on a call" width="19%" />
</p>

<p align="center"><sub>Rendered from the firmware's own drawing code; stops, trips and plants are examples.</sub></p>

> A fork of [giovi321/smalltv-mod](https://github.com/giovi321/smalltv-mod). Not affiliated
> with GeekMagic or Västtrafik.

## Screens

Tap the touch button for the next screen. Hold it to go back to Home.

| Screen | Shows |
|--------|-------|
| Home   | time, weather now, the next trip, the astronaut |
| Hours  | the next 8 hours, rain soon, wind, sunrise and sunset |
| Week   | 7-day forecast |
| Trips  | the next three trips with times and changes |
| Plants | up to four plants that droop as watering falls due. Hold the button to water |
| Info   | WiFi, IP, firmware, uptime |

- **The astronaut** dresses for the weather, waves "GO!" when it is time to
  leave, sleeps at night and wears a hat on special days.
- **Meeting**: switch it on from the web page and the screen shows IN A MEETING,
  whether the camera is on, and until when. It ends at the end time, from the
  web page, or when you hold the button.

## Web page

Made for a phone. Add it to the home screen to use it like an app.

<p align="center">
  <img src="docs/small-astro-tv/web-meeting.png" alt="Base tab during a meeting: red card, camera on, end time" width="30%" />
  <img src="docs/small-astro-tv/web-screens.png" alt="Screens tab: a live picture of the TV and the list of screens" width="30%" />
  <img src="docs/small-astro-tv/web-settings.png" alt="Settings tab: a menu of the settings pages" width="30%" />
</p>

<p align="center"><sub>Base during a meeting, Screens and Settings, on a phone. Example data.</sub></p>

- **Base**: meeting, pick a screen, water a plant, next trip.
- **Screens**: a live picture of the TV.
- **Settings**: stops, plants, display, WiFi, updates, password.

With a password set you log in once per phone. The page is plain HTTP, so only
use it on a network you trust.

## Install

You need a GeekMagic SmallTV Pro (classic ESP32, 8 MB, touch button on top).

1. From the stock firmware, open `http://<device-ip>/update` and upload
   `small-astro-tv-firmware-esp32-pro.bin` from [Releases](../../releases).
2. Join the `SmallTV-Setup` hotspot and pick your 2.4 GHz network.
3. Create an app at [developer.vasttrafik.se](https://developer.vasttrafik.se)
   subscribed to **Planera Resa v4**. Under Settings, Trip and stops, paste its
   *Autentiseringsnyckel* and set your two stops (ids start with 9021).
4. Set your location under Settings, Display (defaults to Gothenburg).
5. Add your plants and set a password under Settings.

Upstream's [flashing guide](https://giovi321.github.io/smalltv-mod/getting-started/flashing/)
covers backups and recovery.

## Build

Requires [PlatformIO](https://platformio.org/).

```bash
cp commute.env.example commute.env   # optional: your stops and birthday as defaults
pio run -e smalltv_esp32_8mb
tools/ota_upload.py <ip> admin <password-file> .pio/build/smalltv_esp32_8mb/firmware.bin
```

Use `tools/ota_upload.py` on a device with a password: a `curl --digest` upload
crashes it. The commute code lives in `src/features/commute/`.

## Credits

- [smalltv-mod](https://github.com/giovi321/smalltv-mod) by giovi321. Its other
  features (ticker, radar, usage meter, themes) are compiled out of this build.
- Fonts from [Inter](https://rsms.me/inter/) by Rasmus Andersson,
  [SIL Open Font License 1.1](https://openfontlicense.org).
- Weather: [Open-Meteo](https://open-meteo.com). Trips: Västtrafik Planera Resa v4.
- Libraries: [Arduino_GFX](https://github.com/moononournation/Arduino_GFX), [ArduinoJson](https://arduinojson.org/).
- The astronaut and the plants are original pixel art.

Provided as-is, no warranty; you flash at your own risk.

## License

[WTFPL](LICENSE).
