#!/usr/bin/env bash
set -euo pipefail

# Build the Pico 2 RP2350A Trice example with CMake + Pico SDK.
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
BUILD_DIR="${SCRIPT_DIR}/build"

cmake -S "${SCRIPT_DIR}" -B "${BUILD_DIR}" \
  -DPICO_SDK_PATH=${PICO_SDK_PATH} \
  -DPICO_BOARD=pico2 \
  -DPICO_PLATFORM=rp2350

cmake --build "${BUILD_DIR}" --parallel
