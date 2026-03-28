#!/usr/bin/env bash

TARGET_DIRS=(core estimation simulation telemetry tests)

for dir in "${TARGET_DIRS[@]}"; do
  find "$dir" \
    \( -name "*.cpp" -o -name "*.hpp" -o -name "*.h" \) \
    -print0 \
  | xargs -0 -r clang-format -i
done
