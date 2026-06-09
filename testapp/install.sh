#!/bin/bash

# ============================================================
# Deploy TestApp to Smart3000 device
# ============================================================

set -e

DEVICE_IP="${1}"
SO_FILE="output/libtestapp.so"
REMOTE_PATH="/usr/lib/app/libtestapp.so"

if [ -z "$DEVICE_IP" ]; then
    echo "Usage: ./install.sh <device-ip>"
    echo "Example: ./install.sh 192.168.8.1"
    exit 1
fi

if [ ! -f "$SO_FILE" ]; then
    echo "ERROR: $SO_FILE not found. Run ./build.sh first."
    exit 1
fi

echo "============================================"
echo "  Deploying TestApp to $DEVICE_IP"
echo "============================================"

# --- Upload .so file ---
echo ""
echo "[1/3] Uploading libtestapp.so..."
scp "$SO_FILE" root@${DEVICE_IP}:${REMOTE_PATH}

# --- Verify upload ---
echo ""
echo "[2/3] Verifying installation..."
ssh root@${DEVICE_IP} "ls -la ${REMOTE_PATH} && echo 'File OK'"

# --- Restart aiapp ---
echo ""
echo "[3/3] Restarting aiapp process..."
ssh root@${DEVICE_IP} << 'EOF'
    # Kill existing aiapp
    killall aiapp 2>/dev/null || true
    sleep 1
    
    # Restart aiapp (it should be auto-restarted by system watchdog)
    # Or start manually:
    # /usr/bin/aiapp &
    
    echo "aiapp will auto-restart via system service."
    echo "Check logs with: logread | grep TestApp"
EOF

echo ""
echo "============================================"
echo "  Deployment Complete!"
echo "============================================"
echo ""
echo "To verify on device:"
echo "  ssh root@${DEVICE_IP}"
echo "  logread | grep TestApp"
echo "  cat /var/log/aiapp.log    # or check aiapp log location"
echo ""
echo "To add config, edit config.json on device:"
echo "  See config/config_entry.json for the entry to add"
echo ""
echo "============================================"