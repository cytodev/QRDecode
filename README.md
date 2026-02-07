# QRDecode
A simple program for decoding qr codes from images.

## Index
- [Building and installing](#building-and-installing)
  - [Prerequisites](#prerequisites)
  - [Installing dependencies](#installing-dependencies)
  - [Installing QRDecode](#installing-qrdecode)
- [Usage](#usage)
  - [Input methods](#input-methods)
  - [Keyboard shortcuts](#keyboard-shortcuts)
  - [Context menu](#context-menu)
- [Contributing](#contributing)
  - [Project structure](#project-structure)
- [License](#license)

## Building and installing
### Prerequisites
- GCC compiler
- cmake
- librsvg (for icon generation)
- gtk4
- opencv (any version will do)
- zbar

### Installing dependencies
#### Arch Linux:
```bash
sudo pacman -S base-devel cmake librsvg gtk4 opencv zbar
```

#### Other distributions:
Different distributions might have different names for the packages depending on naming conventions or the current placing of the planets in your zodiac sign. A good place to start is to look for the package on your distribution's package repository. E.g. https://packages.debian.org/stable/ for Debian or https://launchpad.net/ubuntu/+search for Ubuntu.

### Installing QRDecode
#### GUI application:
1. run `./install.sh`
2. select option 2

This will:
- Generate PNG icons from the SVG source
- Build the application
- Install system-wide to `/usr/local/bin`
- Install desktop entry and icons
- Update icon cache and desktop database

The application will be available in your application menu and can be launched by running `qrdecode-gtk` from the terminal.

Just checking out the project and don't want to install? You can build and run from the project directory:
1. run `./build.sh`
2. select option 2
3. `cd gtk4/build`
4. run `./qrdecode-gtk`

#### Command-line tool:
1. run `./install.sh`
2. select option 1

Just checking out the project and don't want to install? You can build and run from the project directory:
1. run `./build.sh`
2. select option 1
3. `cd cli/build`
4. run `./qrdecode`

## Usage
### Input methods
#### Drag and drop from file manager:
1. Open your file manager
2. Drag an image file containing a QR code
3. Drop it onto the application window

#### Drag from web browser:
1. Find a QR code image on a webpage
2. Drag the image from the browser
3. Drop it onto the application window

Note: Some websites may send page URLs instead of direct image URLs. For best results, right-click the image and select "Open image in new tab", then drag from there.

#### Paste from clipboard:
1. Copy an image to clipboard (screenshot, right-click → Copy Image, etc.)
2. Click the "Paste from Clipboard" button, or press Ctrl+V, or right-click and select "Paste"

### Keyboard shortcuts
- `Ctrl+V`: Paste image from clipboard

### Context menu
Right-click anywhere in the drop zone to access:
- **Paste** (Ctrl+V): Paste image from clipboard
- **Clear**: Remove current image and reset (only enabled when image is loaded)

## Contributing
I consider this project to be feature-complete and not in need of further improvement. You are free to contribute if you feel inclined to do so.

## Project structure
```
.
├── cli/                         # Command-line version
│   ├── build/                   # Compiled binaries
│   ├── src/                     # Source code
│   │   ├── decoder.cpp/hpp      # QR code decoding
│   │   └── main.cpp             # CLI implementation
│   ├── build.sh                 # Automated build script
│   ├── CMakeLists.txt           # Build configuration
│   └── install.sh               # Automated install script
├── gtk4/                        # GTK4 GUI version
│   ├── build/                   # Compiled binaries
│   ├── icons/                   # Application icons
│   │   └── qrdecode.svg         # Source icon
│   ├── src/                     # Source code
│   │   ├── main.cpp             # Application entry point
│   │   ├── window.cpp/hpp       # Main window and UI logic
│   │   └── decoder.cpp/hpp      # QR code decoding
│   ├── build.sh                 # Automated build script
│   ├── CMakeLists.txt           # Build configuration
│   ├── install.sh               # Automated install script
│   └── qrdecode-gtk.desktop     # Desktop entry file
├── .auto.sh                     # Main build/install script
├── build.sh                     # Automated build script
└── install.sh                   # Automated install script
```

## License
This project uses ZBar and OpenCV, which are licensed under the LGPL and Apache 2.0 licenses respectively. GTK4 is licensed under the LGPL. Please ensure compliance with these licenses when distributing this software.
