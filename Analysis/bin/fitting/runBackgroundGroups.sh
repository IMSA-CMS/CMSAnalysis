#!/bin/bash
# Run inside an initialized CMSSW environment. No arguments required.
set -euo pipefail

fitting_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cms_dir="$(cd -- "$fitting_dir/../../.." && pwd)"
analysis_source="$cms_dir/Analysis/src/HiggsKansasStateAnalysis.cc"
fit_macro="$fitting_dir/HiggsBackgroundFit.C"

for executable in scram root python3; do
    if ! command -v "$executable" >/dev/null 2>&1; then
        echo "Missing $executable. Initialize CMSSW with: eval \"\$(scram runtime -sh)\"" >&2
        exit 1
    fi
done

# Every invocation gets a fresh directory, preserving earlier results.
run_dir="$(mktemp -d "$fitting_dir/background-groups-$(date +%Y%m%d-%H%M%S)-XXXXXX")"
cp -p -- "$analysis_source" "$run_dir/HiggsKansasStateAnalysis.cc.original"
cp -p -- "$fit_macro" "$run_dir/HiggsBackgroundFit.C.original"
restore_sources() {
    local status=$?
    trap - EXIT
    cp -p -- "$run_dir/HiggsKansasStateAnalysis.cc.original" "$analysis_source"
    cp -p -- "$run_dir/HiggsBackgroundFit.C.original" "$fit_macro"
    echo "Source settings restored. Results and logs: $run_dir"
    echo "The compiled library still uses the last built group; rebuild before other analysis work."
    exit "$status"
}
trap restore_sources EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

printf 'Group\tROOT output\tFit parameters\n' > "$run_dir/manifest.tsv"
for group in 1 2 3 4; do
    # Change only the active group constant and the two active output constants.
    # Original files (including all commented code) are restored on exit.
    python3 - "$analysis_source" "$fit_macro" "$group" "$run_dir" <<'PY'
import json
import re
import sys
from pathlib import Path

source, macro = map(Path, sys.argv[1:3])
group, output = sys.argv[3:5]

def replace_once(text, pattern, replacement):
    text, count = re.subn(pattern, lambda match: replacement, text, flags=re.MULTILINE)
    if count != 1:
        raise RuntimeError(f'Expected exactly one active setting for {pattern}; found {count}')
    return text

source_text = replace_once(source.read_text(), r'^    const int backgroundGroup = \d+;$',
                           f'    const int backgroundGroup = {group};')
macro_text = macro.read_text()
for constant, filename in [('fitHistsName', f'H++BackgroundFitsGroup{group}.root'),
                           ('fitParameterValueFile', f'H++BackgroundFunctionsGroup{group}.txt')]:
    macro_text = replace_once(macro_text, rf'^const std::string {constant} = .*;$',
                             f'const std::string {constant} = {json.dumps(str(Path(output) / filename))};')
source.write_text(source_text)
macro.write_text(macro_text)
PY
    echo "Building group $group (log: $run_dir/buildGroup${group}.log)"
    if ! (cd "$cms_dir" && scram b -j) > "$run_dir/buildGroup${group}.log" 2>&1; then
        tail -n 60 "$run_dir/buildGroup${group}.log"
        exit 1
    fi
    echo "Fitting group $group (log: $run_dir/fitGroup${group}.log)"
    if ! (cd "$fitting_dir" && root -l -b -q 'HiggsBackgroundFit.C+(true)') > "$run_dir/fitGroup${group}.log" 2>&1; then
        tail -n 60 "$run_dir/fitGroup${group}.log"
        exit 1
    fi
    if [[ ! -s "$run_dir/H++BackgroundFitsGroup${group}.root" ]]; then
        echo "Missing or empty ROOT output for group $group; inspect its fit log." >&2
        exit 1
    fi
    printf '%s\t%s\t%s\n' "$group" "H++BackgroundFitsGroup${group}.root" \
        "H++BackgroundFunctionsGroup${group}.txt" >> "$run_dir/manifest.tsv"
done

echo 'All four groups finished. Inspect the ROOT files and fit logs for artifacts or skipped histograms.'
