#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
NP="${NP:-1}"
BIN="$ROOT/build/mc_molecule"

if [[ ! -x "$BIN" ]]; then
  echo "[build] compiling mc_molecule ..."
  make -C "$ROOT"
fi

if [[ -n "${APPTAINER_IMAGE:-}" ]]; then
  echo "[run] using Apptainer image $APPTAINER_IMAGE"
  apptainer exec --bind "$ROOT":"$ROOT" "$APPTAINER_IMAGE" mpirun -np "$NP" "$BIN" "$@"
else
  mpirun -np "$NP" "$BIN" "$@"
fi
