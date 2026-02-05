#!/usr/bin/env bash

cmake -B build || exit 1;
cmake --build build || exit 1;

cp build/qrdecode qrdecode || exit 1;
