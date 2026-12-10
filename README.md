[![GitHub release (latest by date)](https://img.shields.io/github/v/release/fuzzydada/forecasround?label=latest&color=85C1E9&logo=data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABgAAAAYCAQAAABKfvVzAAAAAmJLR0QA/4ePzL8AAAC0SURBVDjLldLLCcJAFEbhP4oIE1xYhw1pA4JWYRGCVbhxoTshWIUNaAnBgB4XBiTJ3HncbALznXAZIpnDmHnnmSqAS470p2Fn8wrfNEzS+INX++ZS+J6CRZu4lGWWEgVPT2DsfmfFwbMSjiuxcXn8H5gX6Q+S+ZtRDofT7/uXRF5RSmJEncEliS2fDC5JrCPJjVn/lwglQx5M/NxMbO5NwnyQxHknSeOSxIaac+feo0lhn30BIXaN/u4MXmAAAAAASUVORK5CYII=)](https://github.com/fuzzydada/forecasround/releases/latest)
[![GitHub All Releases](https://img.shields.io/github/downloads/fuzzydada/forecasround/total?label=downloads&logo=github)](https://github.com/fuzzydada/forecasround/releases/latest/download/forecasround.pbw)
[![Platform](https://img.shields.io/badge/platform-gabbro-red?logo=data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABgAAAAYCAQAAABKfvVzAAAAAmJLR0QA/4ePzL8AAAC1SURBVDjL1ZSxDoIwFEWbMOLE6qgYdlb5FUkMFEOMox8pJsJg/A4HmGqOkwZtoTRx8b7t5p6h6X1PCIMIiIgIxBQxo+GlGt8OHOhrb4t73D6AK944sONbxVg8p9OAjmwovuLBiRLZm5IKxdIMpMBacxNgYwYkEGtuDNyZuwEG3waEbsDR9Q3yb4AUSFw+LkRRadU4o1gMtSmj1crXsh3ra6EB+W8XyHlFhcCnfscvE46A7cw8Ab9fQsIsgqKzAAAAAElFTkSuQmCC)](https://developer.rebble.io/developer.pebble.com/guides/tools-and-resources/hardware-information/index.html)
[![GitHub](https://img.shields.io/github/license/fuzzydada/forecasround?color=blue&logo=data%3Aimage%2Fpng%3Bbase64%2CiVBORw0KGgoAAAANSUhEUgAAABgAAAAYCAYAAADgdz34AAAACXBIWXMAAAsTAAALEwEAmpwYAAAB7ElEQVRIie2TPWsUURSGnxsWjLosIgTJLpL8AbWwUKwjgpg%2FYEAQxCiCSLKgsAppBG38AFNolU72P4hlrLZQEwsVxSD4AWmyKFmLPBY5wWGys9ktBAtfGJh73o9z7p078K9ATeqkOqWmv9Fg0j84269vaIAelcx7u19TaSeBOgocBYaBlxE%2Bop4BWimlL32PqJ5Sj6hVdVZtqRsWYyM0dbUW3tNF4eM9gt6py5n1ctSKMF7U5IL6NkRN9ZxaC24uEzAXtVponkb9vTrd64h2qSshvpzjtjXIcBej%2FlkdznL5WzQNjALPgUZeXDQUcCs8B4BLRcI96lf1cXyPjjqz0w7Ua6EdU59Ext5uDa6rP9VqrB%2Bq39VyUQO1rH5TH8S6Ghk38uEVdVW9k6mNqG210aNBQ11TRzK%2Bu5FVASjFywKwH9id%2B4AfgLr6usuOJ4E68BG4om5Rw5G1oJ4vAevAsSCvbju7TYwV1PbFc7gLfxxYH0op%2FQJOAktdRB3gNvCoCzcfXKcLtwRMpJQ6JYCU0hvgkHoipqkAn4BnKaVVgMwREB6Bm%2Bp9YCJ2tAa8SiktbulKOdMisMgAiAGag3i2QZ2JG7WFdvYf6TlAj9CDwBSbt2IWKOckbeAe8ANoppRWBp26Zf94MVD4f2TxGzyXVgXKldOBAAAAAElFTkSuQmCC)](https://www.gnu.org/licenses/gpl-3.0)

# ForecasRound

**A fork of [ForecasWatch2](https://github.com/mattrossman/forecaswatch2) for the Pebble Round 2 (`gabbro`).**

The original ForecasWatch2 targets rectangular Pebbles. Its layout runs edge to edge, so on the round 260×260 screen of the Pebble Round 2 the corners cut off the status icons, the weekend columns of the calendar, the ends of the weather row and the graph's labels. ForecasRound rebuilds the layout for the round screen and supports **only** `gabbro`. For rectangular watches, use the [original](https://github.com/mattrossman/forecaswatch2).

**[Get it on the Pebble app store](https://apps.repebble.com/e671b0e392ca49f6a896a1de)**

## Screenshot

<img src="screenshot/gabbro/round-layout.png" width="260" alt="ForecasRound on the Pebble Round 2: step count above the time, Bluetooth and battery beside it, weather row and forecast graph across the middle, two-week calendar and month below">

## What changed for the round screen

The round screen is widest through the middle (about 240px between y=80 and y=180) and narrows to about 165px 30px from the top or bottom. The original stacked the two widest elements, the 7-column calendar and the 24-hour graph, in the narrowest bands. This fork re-stacks everything to fit the circle:

- **Time on top, larger.** The time sits in the upper band in a bundled 56px Roboto Bold (the system Roboto stops at 49px). LECO and Bitham remain available.
- **Status icons beside the time.** Bluetooth sits to the left of the time, with the quiet-time icon under it, and an upright battery sits to the right. The original put them in the top corners, which the round screen cuts off. The icons are redrawn larger so they stay legible.
- **Steps above the time.** Today's step count fills the narrow arc above the time when health tracking is on.
- **Weather row and graph through the wide middle.** The current temperature, city and next sunrise/sunset use a larger font, and the forecast graph spans the widest part of the screen with all its hour labels and hi/lo temperatures visible.
- **Two-week calendar at the bottom.** The calendar shows two weeks instead of three, in columns narrow enough that the weekend dates stay on screen. The month and year sit on the bottom arc beneath it.

Other changes in this fork:

- **No telemetry.** The upstream telemetry, its backend, and every other connection to the original author's servers are removed. The watchface contacts only the weather and geocoding services you configure.
- **Its own app ID**, so it installs alongside the original rather than replacing it.
- **Built for the current Pebble SDK (4.44)**, declaring the permissions it uses (location, internet access to the weather services, health).

## Features

* Current time, with optional AM/PM
* Battery indicator
* Today's step count (when health tracking is on)
* 2 week calendar
* 24 hour weather forecast (updates every 30 minutes)
* Bluetooth connection indicator
* Vibrate on disconnect
* Quiet time indicator
* Night shading
* Multiple weather providers (Weather Underground*, OpenWeatherMap, Open-Meteo)
* Current temperature
* Temperature forecast (red line)
* Precipitation probability forecast (blue area) and amount (green bars)
* City where forecast was fetched
* Next sunrise or sunset time
* GPS or manual location entry
* Fahrenheit and Celsius temperatures
* Customize time font and color
* Customize colors for Sundays, Saturdays, and US federal holidays
* Offline configuration page

*\* Using a hacky workaround*

## Platforms

Only the Pebble Round 2 (`gabbro`) is supported.

## Installation

Install ForecasRound from the [Pebble app store](https://apps.repebble.com/e671b0e392ca49f6a896a1de). The app store listings for ForecasWatch2 are the original, rectangular version.

To sideload it instead, use the modern Pebble app on [iOS](https://repebble.com/app) or [Android](https://repebble.com/app), which installs `.pbw` files directly. Download `forecasround.pbw` from the [releases](https://github.com/fuzzydada/forecasround/releases), or build it yourself.

## Building

Requires Node.js and [pebble-tool](https://github.com/coredevices/pebble-tool). `scripts/build.sh release` writes `build/forecasround.pbw`; `scripts/install-phone.sh <phone-ip> release` builds and installs it through the Pebble app's developer connection.

Original ForecasWatch2 by [Matt Rossman](https://github.com/mattrossman) ([tip jar](https://paypal.me/mttrssmn)).
