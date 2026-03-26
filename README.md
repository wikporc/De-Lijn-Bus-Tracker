# De-Lijn-Bus-Tracker

A C++ application that fetches real-time bus arrival data from the De Lijn API and displays it. Currently designed as a local Linux prototype that simulates a 16x2 I2C LCD screen, with the ultimate goal of running on an ESP32 microcontroller.

The purpose of this app is simple: I have a bus stop next to my house, and I can check if it's running on time/late with De Lijn's Android App, but sometimes when I'm in a morning rush, it would be more useful to have a simple I2C LCD screen sticked to my wall so I can take a quick glance instead of having to check it myself.

## Prerequisites & Installation

The application requires a C++17 compatible compiler and the following libraries:

*   **CMake** (version 3.10 or higher)
*   **libcurl** (for handling API requests)
*   **nlohmann-json** (for JSON parsing)

### Installation Example
Install these dependencies using your system's package manager. For example:

*   **Arch**: `sudo pacman -S base-devel cmake curl nlohmann-json`
*   **Ubuntu/Debian**: `sudo apt install build-essential cmake libcurl4-openssl-dev nlohmann-json3-dev`

2. **Get an API Key:**
   Register at the [De Lijn Open Data Portal](https://portal.delijn.be/) to receive a primary subscription key.

## Configuration

The application requires two files in the root directory: `.env` and `config.json`. You can copy the provided examples to get started.

### 1. `.env` (API Keys)
Create a `.env` file and add your subscription key:
```env
DELIJN_API_KEY_1=your_primary_subscription_key_here
```

### 2. `config.json` (Application Settings)
Create a `config.json` file to configure your stops and display timings.

```json
{
  "stops": [
    {
      "id": "202822",
      "entity_id": "2",
      "name": "Merelbeke Home"
    }
  ],
  "poll_interval": 60,
  "header_display_time": 2,
  "buses_display_time": 5,
  "display": "console"
}
```

#### Configuration Options Explained:
*   `stops`: A list of the bus stops you want to track.
    *   `id`: The official De Lijn stop ID (found on the physical stop sign or in their app).
    *   `entity_id`: The regional entity ID. **IMPORTANT: While the API can find a stop without this, it is CRITICAL for translating internal line numbers to the correct public bus numbers** (e.g., distinguishing between Bus 40 in Ghent vs Bus 405 in Antwerp). If omitted, it defaults to "2".
        *   `1`: Antwerpen
        *   `2`: Oost-Vlaanderen
        *   `3`: Vlaams-Brabant
        *   `4`: Limburg
        *   `5`: West-Vlaanderen
    *   `name`: A friendly nickname for the stop. **Note: If this name exceeds 16 characters, it will be automatically truncated** to fit the physical LCD display.
*   `poll_interval`: How often (in seconds) the application fetches fresh data from the De Lijn servers. Default is `60`.
*   `header_display_time`: How many seconds the "Splash Screen" (showing the stop name and last sync time) remains visible before switching to the bus arrivals.
*   `buses_display_time`: How many seconds the actual bus arrivals remain visible before the screen cycles to the next stop.
*   `display`: The output target. Currently, only `"console"` is supported.

### Reading the Display
The display simulates a 16x2 character LCD:
*   **Splash Screen**: Shows the stop name, current time, and last sync time.
*   **Arrivals**: Shows the line, destination, and minutes until arrival.
    *   An asterisk (`*`) before the minutes (e.g., `*5`) indicates **Real-Time** data.
    *   A space before the minutes (e.g., ` 12`) indicates **Scheduled** data. This might be useful for displaying buses that have not physically left their original station yet, so they don't have real time data available yet. For example in the nights, when there are no buses going anywhere.

## Building and Running

```bash
mkdir -p build && cd build
cmake ..
make
./bus-tracker
```