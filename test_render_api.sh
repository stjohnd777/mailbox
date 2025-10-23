#!/bin/bash

echo "Testing Crow Server Image Rendering API"
echo "========================================"

# Test 1: Basic text rendering
echo "1. Creating basic text image..."
curl -s -X POST -H "Content-Type: application/json" \
     -d '{"text":"Hello World!", "width":400, "height":200, "font_size":2}' \
     http://localhost:8080/render --output basic_text.png

if [ -f "basic_text.png" ]; then
    echo "   ✓ basic_text.png created ($(stat -c%s basic_text.png) bytes)"
else
    echo "   ✗ Failed to create basic_text.png"
fi

# Test 2: Custom colors
echo "2. Creating image with custom colors..."
curl -s -X POST -H "Content-Type: application/json" \
     -d '{"text":"Colorful!", "width":600, "height":150, "font_size":3, "bg_color":[50, 150, 250], "text_color":[255, 255, 0]}' \
     http://localhost:8080/render --output colored_text.png

if [ -f "colored_text.png" ]; then
    echo "   ✓ colored_text.png created ($(stat -c%s colored_text.png) bytes)"
else
    echo "   ✗ Failed to create colored_text.png"
fi

# Test 3: Large image
echo "3. Creating large image..."
curl -s -X POST -H "Content-Type: application/json" \
     -d '{"text":"BIG TEXT", "width":1000, "height":400, "font_size":5, "bg_color":[20, 20, 20], "text_color":[0, 255, 128]}' \
     http://localhost:8080/render --output big_text.png

if [ -f "big_text.png" ]; then
    echo "   ✓ big_text.png created ($(stat -c%s big_text.png) bytes)"
else
    echo "   ✗ Failed to create big_text.png"
fi

# Test 4: Minimal parameters (using defaults)
echo "4. Creating image with minimal parameters..."
curl -s -X POST -H "Content-Type: application/json" \
     -d '{"text":"Minimal"}' \
     http://localhost:8080/render --output minimal_text.png

if [ -f "minimal_text.png" ]; then
    echo "   ✓ minimal_text.png created ($(stat -c%s minimal_text.png) bytes)"
else
    echo "   ✗ Failed to create minimal_text.png"
fi

echo ""
echo "Summary of generated images:"
ls -la *.png 2>/dev/null || echo "No PNG files found"

echo ""
echo "You can view these images with: eog *.png"
echo "Or copy them to view elsewhere."