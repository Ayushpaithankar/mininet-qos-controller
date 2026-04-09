#!/bin/bash

echo "=============================================="
echo "   Simple QoS Priority Controller - Mininet   "
echo "=============================================="

echo "[1] Cleaning previous Mininet configurations..."
sudo mn -c

echo "[2] Checking if Open vSwitch is running..."
sudo systemctl start openvswitch-switch

echo "[3] Starting Mininet with QoS Topology..."
sudo mn --custom qos_topology.py \
--topo qostopo \
--switch ovsk,protocols=OpenFlow13 \
--controller=none

echo "[4] Mininet session ended."
