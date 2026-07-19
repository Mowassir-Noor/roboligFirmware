#!/bin/bash
# Simple launch script for RoboLig Link Visualizer

PORT=8000
echo "=== Starting RoboLig Link Visualizer Server ==="
echo "Access the dashboard locally at: http://localhost:$PORT"
echo "Press Ctrl+C to stop the server."
echo ""

# Start Python HTTP Server from the roboVisualizer directory
python3 -m http.server $PORT --directory roboVisualizer
