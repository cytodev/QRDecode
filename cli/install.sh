#!/usr/bin/env bash

set -e;

ROOT_PATH="$(dirname "$(realpath "${0}")")";

function main {
    local dir="${1:-ROOT_PATH}";
    local name=$(grep -iE '^project\(' "${dir}/CMakeLists.txt" | sed -E 's/.*\(([^ )]+).*/\1/');
    local build_dir="build";

    . "${dir}/build.sh";

    echo "Installing ${name}...";

    cd "${dir}";

    sudo cmake --install ${build_dir};

    echo "";
    echo "Installation complete!";
    echo "You can now run '${name}' from the terminal.";
}

main "${@}";
