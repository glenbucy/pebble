# Testing Your Pebble Watchface

## Quick Start

### 1. Build the Watchface

```bash
./build.sh
```

### 2. Test on Emulator

```bash
pebble install --emulator basalt
```

This will:
- Build the watchface (if not already built)
- Launch the Pebble Time emulator
- Install the watchface on the emulator

**Emulator Controls:**
- **Up Button**: `↑` Arrow key
- **Select Button**: `Enter` key
- **Down Button**: `↓` Arrow key
- **Back Button**: `Backspace` key

### 3. Install on Your Real Pebble Watch

#### Prerequisites:
1. Install the **rePebble** mobile app on your phone:
   - iOS: [App Store](https://apps.apple.com/app/repebble/id1535093019)
   - Android: [Google Play](https://play.google.com/store/apps/details?id=com.rebble.rebble)

2. Connect your Pebble watch to the rePebble app

#### Installation Steps:

**Option A: Using CloudPebble (Recommended)**

1. **Enable Dev Connect in rePebble app:**
   - Open rePebble app
   - Go to **Devices** → Tap the **3 dots** (⋮) → **Enable Dev Connect**
   - Sign in with GitHub

2. **Login to Pebble CLI:**
   ```bash
   pebble login
   ```
   - This will open a browser to authenticate with GitHub
   - Sign in and authorize the Pebble CLI

3. **Install via CloudPebble:**
   ```bash
   pebble install --cloudpebble
   ```
   - This uploads your watchface to CloudPebble
   - The watchface will appear in your rePebble app
   - You can install it from there

**Option B: Direct Install (if supported)**

```bash
pebble install --phone <your-phone-ip>
```

## Accessing Settings (Once JavaScript Config is Working)

Once the JavaScript configuration page is set up:

1. **In the rePebble app:**
   - Go to **Watchfaces**
   - Find your watchface
   - Tap the **gear icon** (⚙️) or **Settings** button
   - This will open the configuration page in your browser

2. **Configure:**
   - Choose time format (System/12h/24h)
   - Set your daily step goal
   - Click **Save Settings**
   - Settings will be sent to your watchface

## Current Status

⚠️ **Note:** The JavaScript configuration page is temporarily disabled due to a webpack build issue. The watchface will work with default settings:
- Time format: System default
- Step goal: 10,000 steps

To enable the config page:
1. Host `config.html` on a web server
2. Update the URL in `src/pkjs/index.js`
3. Resolve the webpack build issue

## Troubleshooting

### Build Fails
- Make sure Python 3.12 is installed: `python3.12 --version`
- Check that Pebble SDK is installed: `pebble sdk list`

### Can't Connect to Watch
- Make sure your watch is connected to the rePebble app
- Check that Dev Connect is enabled
- Try restarting the rePebble app

### Settings Don't Work
- The JavaScript config page needs to be set up first
- For now, settings use defaults (can be changed in code)

## Testing Checklist

- [ ] Watchface builds successfully
- [ ] Watchface displays on emulator
- [ ] Time updates correctly
- [ ] Date displays correctly
- [ ] Battery percentage shows
- [ ] Step counter works
- [ ] Progress bar updates
- [ ] Watchface installs on real watch
- [ ] All features work on real watch

