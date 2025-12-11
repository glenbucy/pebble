# Configuration Page Setup

This watchface uses a JavaScript configuration page that appears in the Pebble mobile app, just like other watchfaces.

## Setup Instructions

### 1. Host the Configuration HTML File

You need to host the `config.html` file on a web server. Here are some options:

**Option A: GitHub Pages (Recommended)**
1. Create a new GitHub repository
2. Upload `config.html` to the repository
3. Enable GitHub Pages in repository settings
4. Update the URL in `src/pkjs/index.js` to point to your GitHub Pages URL

**Option B: Use raw.githack.com**
1. Upload `config.html` to a GitHub repository
2. Use the raw.githack.com URL format:
   ```
   https://raw.githack.com/yourusername/yourrepo/main/config.html
   ```
3. Update the URL in `src/pkjs/index.js`

**Option C: Use a free hosting service**
- Netlify
- Vercel
- GitHub Pages
- Any static file hosting service

### 2. Update the Configuration URL

Edit `src/pkjs/index.js` and replace this line:
```javascript
var url = 'https://raw.githack.com/yourusername/pebble-config/master/config.html';
```

With your actual hosted URL.

### 3. How It Works

1. User opens the watchface settings in the Pebble mobile app
2. The JavaScript file (`src/pkjs/index.js`) opens the configuration page
3. User changes settings and clicks "Save Settings"
4. Settings are sent to the watchface via AppMessage
5. Watchface saves settings and updates the display

### 4. Testing

After hosting the config.html file and updating the URL:
1. Build the watchface: `./build.sh`
2. Install on emulator or device
3. Open the watchface settings in the Pebble app
4. The configuration page should open in your browser
5. Change settings and save
6. Settings will be applied to the watchface

## Current Features

- **Time Format**: Choose between System Default, 12-Hour, or 24-Hour
- **Step Goal**: Set your daily step goal (1000-50000 steps)

