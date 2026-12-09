#!/usr/bin/env bash

set -euo pipefail

source "$(dirname "$0")/lib/env.sh"

profile="dev"

if [[ "${1:-}" == "release" || "${1:-}" == "dev" ]]; then
  profile="$1"
  shift
fi

if [[ "${1:-}" == "--" ]]; then
  shift
fi

scripts/ensure-pebble-sdk.sh
scripts/prepare-package.sh "$profile"
node scripts/prepare-fixture.js
pebble build "$@"

if [[ "$profile" == "dev" ]]; then
  cp build/forecasround.pbw build/forecasround-dev.pbw
fi
