#!/bin/bash
set -e

ROOT_PATH="$(dirname "$(realpath "${0}")")";

echo "Generating PNG icons from SVG...";
cd "${ROOT_PATH}/icons" || exit 1;
rsvg-convert -w 256 -h 256 qrdecode.svg -o qrdecode-256.png || exit 1;
rsvg-convert -w 128 -h 128 qrdecode.svg -o qrdecode-128.png || exit 1;
rsvg-convert -w 48 -h 48 qrdecode.svg -o qrdecode-48.png || exit 1;

echo "Building QR Scanner..."
cd "${ROOT_PATH}" || exit 1;
cmake -B build || exit 1;
cmake --build build || exit 1;

echo "Installing QR Scanner..."
cd "${ROOT_PATH}" || exit 1;
sudo cmake --install build || exit 1;

echo "Updating icon cache..."
sudo gtk-update-icon-cache -f -t /usr/share/icons/hicolor || true

echo "Updating desktop database..."
sudo update-desktop-database /usr/share/applications || true

echo ""
echo "Installation complete!"
echo "You can now launch QR Scanner from your application menu or run 'qrdecode-gtk' from the terminal."
