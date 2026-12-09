# Sourced by the entry scripts in scripts/: run from the repo root and load .env.
#
# Variables already set in the environment win over .env, so one-off overrides
# like `FIXTURE=readme scripts/build.sh` work. .env is parsed as KEY=VALUE lines,
# not executed.

cd "$(dirname "${BASH_SOURCE[0]}")/../.."

if [[ -f .env ]]; then
  while IFS= read -r line || [[ -n "$line" ]]; do
    line="${line%$'\r'}"
    if [[ ! "$line" =~ ^[[:space:]]*(export[[:space:]]+)?([A-Za-z_][A-Za-z0-9_]*)=(.*)$ ]]; then
      continue
    fi
    key="${BASH_REMATCH[2]}"
    value="${BASH_REMATCH[3]}"
    if [[ "$value" =~ ^\"(.*)\"$ || "$value" =~ ^\'(.*)\'$ ]]; then
      value="${BASH_REMATCH[1]}"
    fi
    if [[ -z "${!key+set}" ]]; then
      export "$key=$value"
    fi
  done < .env
  unset line key value
fi
