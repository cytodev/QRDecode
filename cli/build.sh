#!/usr/bin/env bash

set -e;

ROOT_PATH="$(dirname "$(realpath "${0}")")";

function main {
    local dir="${1:-ROOT_PATH}";
    local name=$(grep -iE '^project\(' "${dir}/CMakeLists.txt" | sed -E 's/.*\(([^ )]+).*/\1/');
    local build_dir="build";

    echo "Building ${name}...";

    cd "${dir}";

    cmake -B "${build_dir}";
    cmake --build "${build_dir}";

    echo "";
    echo "Build complete!";
    echo "Binary compiled to ${dir}/${build_dir}/${name}";
}

main "${@}";
