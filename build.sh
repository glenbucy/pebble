#!/bin/bash
# Build script that uses Python 3.12 explicitly
cd "$(dirname "$0")"
PYTHON=/opt/homebrew/bin/python3.12 /opt/homebrew/bin/python3.12 "/Users/blackmacbook/Library/Application Support/Pebble SDK/SDKs/current/sdk-core/pebble/waf" configure
PYTHON=/opt/homebrew/bin/python3.12 /opt/homebrew/bin/python3.12 "/Users/blackmacbook/Library/Application Support/Pebble SDK/SDKs/current/sdk-core/pebble/waf" build

