#!/bin/bash

# Script to compile and install test app to Smart3000
# Usage: ./install_test.sh <device_ip>

DEVICE_IP=${1:-"192.168.8.1"}
APP_NAME="testapp"

echo "Installing $APP_NAME to Smart3000 at $DEVICE_IP"

# Step 1: Build the app
echo "Step 1: Building app..."
./build.sh

if [ $? -ne 0 ]; then
    echo "Build failed!"
    exit 1
fi

# Step 2: Copy to device temporary directory
echo "Step 2: Copying to device..."
scp output/lib${APP_NAME}.so root@${DEVICE_IP}:/tmp/

# Step 3: Move to correct location on device
echo "Step 3: Installing on device..."
ssh root@${DEVICE_IP} "mv /tmp/lib${APP_NAME}.so /usr/lib/app/"

# Step 4: Restart aiapp service
echo "Step 4: Restarting aiapp service..."
ssh root@${DEVICE_IP} "killall aiapp || true && sleep 2 && /usr/bin/aiapp &"

echo ""
echo "========================================="
echo "Installation Complete!"
echo "Check logs on device: tail -f /tmp/testapp.log"
echo "Check alarms: cat /tmp/testapp_alarms.log"
echo "========================================="