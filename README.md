# My Pebble Watchface

A simple Pebble watchface that displays the current time and date.

## Prerequisites

- Python 3.10-3.12 (Python 3.13+ has compatibility issues with the SDK)
- Pebble SDK installed via `pebble sdk install latest`
- Pebble CLI tool installed via `uv tool install pebble-tool`

**Note:** If you have Python 3.13 or 3.14 installed, you may need to:
1. Install Python 3.12: `brew install python@3.12`
2. Reinstall pebble-tool with Python 3.12: `uv tool install --python python3.12 pebble-tool`

## Building

To build this watchface, run:

```bash
pebble build
```

If you encounter Python version issues, you can use the provided build script:

```bash
./build.sh
```

**Note:** The build script requires Python 3.12 and the necessary dependencies (pypng, freetype-py, sh) to be installed.

## Installing

### On Emulator

To install on the Pebble Time emulator:

```bash
pebble install --emulator basalt
```

### On Device

1. Install the Pebble mobile app from [rePebble.com/app](https://repebble.com/app)
2. In the app, go to Devices -> tap 3 dots -> Enable Dev Connect -> Sign into GitHub
3. Run:
   ```bash
   pebble login  # Sign into GitHub
   pebble install --cloudpebble
   ```

## Features

- Displays current time in 12 or 24-hour format (based on watch settings)
- Displays current date (day of week, month, day)
- Updates every minute

## Customization

## Project Structure

- `package.json` - Project configuration (replaces appinfo.json in modern SDK)
- `wscript` - Build configuration file
- `src/c/main.c` - Main watchface source code

## Customization

You can customize the watchface by editing `src/c/main.c`:
- Change fonts
- Adjust colors
- Modify layout
- Add additional features

