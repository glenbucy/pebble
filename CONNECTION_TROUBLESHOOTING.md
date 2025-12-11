# Pebble Watch/Phone Connection Troubleshooting

## Quick Checklist

### 1. Is your watch connected to the rePebble app?

**Check in rePebble app:**
- Open the rePebble app on your phone
- Go to **Devices** tab
- Your watch should appear in the list
- Make sure it shows as "Connected" or "Paired"

**If not connected:**
- Make sure Bluetooth is enabled on both phone and watch
- Try unpairing and re-pairing the watch
- Restart both the watch and the phone
- Make sure the watch has battery

### 2. Is Dev Connect enabled?

**In rePebble app:**
1. Go to **Devices**
2. Tap the **3 dots** (⋮) menu
3. Look for **"Enable Dev Connect"** or **"Developer Mode"**
4. Make sure it's **ON/Enabled**
5. You may need to sign in with GitHub

**Important:** Dev Connect must be enabled for `pebble install` to work!

### 3. Are you logged into Pebble CLI?

```bash
pebble login
```

This should:
- Open a browser window
- Ask you to sign in with GitHub
- Authorize the Pebble CLI

**Check login status:**
```bash
pebble whoami
```

### 4. Check Connection Status

**List available devices:**
```bash
pebble list
```

**Ping your watch:**
```bash
pebble ping
```

**Check phone connection:**
```bash
pebble ping --phone
```

## Common Issues and Solutions

### Issue: "No devices found"

**Solutions:**
1. Make sure rePebble app is open on your phone
2. Make sure Dev Connect is enabled in rePebble app
3. Try restarting the rePebble app
4. Make sure your phone and computer are on the same Wi-Fi network (for phone connection)
5. For watch connection, make sure Bluetooth is enabled

### Issue: "Connection refused" or "Cannot connect"

**Solutions:**
1. **Restart rePebble app** on your phone
2. **Restart Dev Connect** in rePebble app (turn off, then on again)
3. **Check firewall** - make sure your computer's firewall isn't blocking the connection
4. **Check network** - phone and computer must be on same Wi-Fi network
5. **Try USB connection** if available (for some Android devices)

### Issue: "Authentication failed" or "Not logged in"

**Solutions:**
```bash
pebble logout
pebble login
```

### Issue: Watch shows in rePebble but not in CLI

**Solutions:**
1. Make sure **Dev Connect is enabled** in rePebble app
2. Try **restarting Dev Connect** (disable, then enable again)
3. Make sure you're **logged into Pebble CLI** (`pebble login`)
4. Try **restarting the rePebble app**

## Step-by-Step Connection Process

### For Watch Connection:

1. **Pair watch with phone:**
   - Open rePebble app
   - Go to Devices
   - Follow pairing instructions if watch isn't connected

2. **Enable Dev Connect:**
   - In rePebble app: Devices → 3 dots → Enable Dev Connect
   - Sign in with GitHub if prompted

3. **Login to CLI:**
   ```bash
   pebble login
   ```

4. **Check connection:**
   ```bash
   pebble list
   pebble ping
   ```

5. **Install watchface:**
   ```bash
   pebble install --cloudpebble
   ```

### For Phone Connection (Alternative):

If direct watch connection doesn't work, you can install via phone:

1. **Enable Dev Connect** in rePebble app
2. **Find your phone's IP address:**
   - iOS: Settings → Wi-Fi → tap (i) next to network
   - Android: Settings → About phone → Status → IP address

3. **Install via phone:**
   ```bash
   pebble install --phone <phone-ip-address>
   ```

## Alternative: Manual Installation

If CLI connection doesn't work, you can manually install:

1. **Build the watchface:**
   ```bash
   ./build.sh
   ```

2. **Find the .pbw file:**
   - Location: `build/pebble.pbw`

3. **Transfer to phone:**
   - Email it to yourself
   - Use cloud storage (Dropbox, Google Drive, etc.)
   - Use AirDrop (iOS) or file sharing

4. **Install via rePebble app:**
   - Open rePebble app
   - Go to Watchfaces
   - Tap "+" or "Add Watchface"
   - Select "Install from file"
   - Choose the .pbw file

## Still Having Issues?

1. **Check rePebble app version** - make sure it's up to date
2. **Check Pebble SDK version:**
   ```bash
   pebble sdk list
   ```
3. **Try different connection method** (watch vs phone)
4. **Check rePebble documentation:** https://developer.repebble.com/
5. **Check rePebble Discord/Community** for help

## Quick Test Commands

```bash
# Check if logged in
pebble whoami

# List devices
pebble list

# Ping watch
pebble ping

# Ping phone
pebble ping --phone

# Install (if connected)
pebble install --cloudpebble
```

