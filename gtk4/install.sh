#!/usr/bin/env bash

set -e;

ROOT_PATH="$(dirname "$(realpath "${0}")")";

function main {
    local dir="${1:-ROOT_PATH}";
    local name=$(grep -iE '^project\(' "${dir}/CMakeLists.txt" | sed -E 's/.*\(([^ )]+).*/\1/');
    local build_dir="build";

    . "${dir}/build.sh";

    echo "Generating PNG icons from SVG...";

    cd "${dir}/icons";

    rsvg-convert -w 256 -h 256 qrdecode.svg -o qrdecode-256.png;
    rsvg-convert -w 128 -h 128 qrdecode.svg -o qrdecode-128.png;
    rsvg-convert -w 48 -h 48 qrdecode.svg -o qrdecode-48.png;

    echo "Installing ${name}...";

    cd "${dir}";

    sudo cmake --install build;

    echo "Updating icon cache...";

    sudo gtk-update-icon-cache -f -t /usr/share/icons/hicolor || true;

    echo "Updating desktop database...";

    sudo update-desktop-database /usr/share/applications || true;

    echo "";
    echo "Installation complete!";
    echo "You can now launch the application from your application menu or run '${name}' from the terminal.";
}

main "${@}";
