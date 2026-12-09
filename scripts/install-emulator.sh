#!/usr/bin/env bash

set -euo pipefail

source "$(dirname "$0")/lib/env.sh"

# The emulator paints outside the round screen black; outline the screen edge in
# emulator builds (set SHOW_SCREEN_EDGE=0 to turn it off).
export SHOW_SCREEN_EDGE="${SHOW_SCREEN_EDGE:-1}"

profile="dev"
emulator="${PEBBLE_EMULATOR:-gabbro}"
install_args=()

if [[ "${1:-}" == "release" || "${1:-}" == "dev" ]]; then
  profile="$1"
  shift
fi

if [[ "${1:-}" == "--" ]]; then
  shift
fi

while (($#)); do
  case "$1" in
    --emulator)
      if [[ -z "${2:-}" ]]; then
        echo "Missing value for --emulator" >&2
        exit 1
      fi
      emulator="$2"
      shift 2
      ;;
    --emulator=*)
      emulator="${1#*=}"
      shift
      ;;
    gabbro)
      emulator="$1"
      shift
      ;;
    *)
      install_args+=("$1")
      shift
      ;;
  esac
done

if [[ "$profile" == "dev" ]]; then
  scripts/build.sh dev
  pbw_path="build/forecasround-dev.pbw"
else
  scripts/build.sh release
  pbw_path="build/forecasround.pbw"
fi

# Start every install from a clean emulator state. Stop the emulator first:
# wiping under a running one deletes its phone-side storage mid-session.
# `pebble kill` only signals it, so wait for it to exit; otherwise the install can
# connect to the dying emulator and fail with "Connection refused".
pebble kill
for _ in $(seq 50); do
  pgrep -x qemu-pebble >/dev/null || pgrep -f -- "-m pypkjs" >/dev/null || break
  sleep 0.2
done
pebble wipe

if ((${#install_args[@]})); then
  pebble install "$pbw_path" --emulator "$emulator" "${install_args[@]}"
else
  pebble install "$pbw_path" --emulator "$emulator"
fi
