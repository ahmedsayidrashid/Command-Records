#!/usr/bin/env bash
set -euxo pipefail

# set -e: exit on error
# set -u: exit on undefined variable
# set -x: print commands
# set -o pipefail: exit on pipe error

# Rebuild cmd_records and install it to ~/.local/bin
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PREFIX="${HOME}/.local"

cd "$ROOT"

echo "Configuring..."
cmake -S . -B build

echo "Building..."
cmake --build build

echo "Installing to ${PREFIX}/bin..."
cmake --install build --prefix "$PREFIX"

echo "Done. Installed: ${PREFIX}/bin/cmd_records"
echo "Run from any directory: cmd_records --show"
