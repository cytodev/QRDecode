#!/usr/bin/env bash

set -e;

ROOT_PATH="$(dirname "$(realpath "${0}")")";

INPUT_FILE=;
VARIANTS=;
CHOICE=;

for INPUT_FILE in "${ROOT_PATH}/"**"/$(basename "${0}")"; do
    VARIANTS+=("$(basename "$(dirname "${INPUT_FILE}")")");
done

NUM_CHOICES=${#VARIANTS[@]};

while [[ -z "${CHOICE}" ]]; do
    printf "Please select a variant\n";

    for (( i=1; i<NUM_CHOICES; i++ )); do
        printf "  %s) %s\n" "$(( i ))" "${VARIANTS[${i}]}";
    done

    read -r -p " > " CHOICE </dev/tty;

    CHOICE=$((CHOICE));

    if [[ -z "${CHOICE}" ]] || [[ ${CHOICE} -lt 1 ]] || [[ ${CHOICE} -ge ${NUM_CHOICES} ]]; then
        printf "%bE: Invalid choice%b\n" "\e[1;31m" "\e[m";

        CHOICE=;

        continue;
    fi
done

. "${ROOT_PATH}/${VARIANTS[${CHOICE}]}/$(basename "${0}")" "${ROOT_PATH}/${VARIANTS[${CHOICE}]}";
