#!/bin/bash
# Build the browser pages of run.js: build.sh [movie...]   (default: all four)
#   OUT   where to (default: SWFRecomp/build/input_probe, ignored by git); pages in $OUT/web/<movie>/
# EM_COMPILER_WRAPPER=ccache makes a second build quick.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
OUT="${OUT:-${ROOT}/SWFRecomp/build/input_probe}"
[ $# -gt 0 ] || set -- avm1_input avm1_wheel avm2_input avm2_wheel
python3 "${ROOT}/tools/browser-test/input_probe/make_movies.py" "${OUT}/tests" >/dev/null
TESTS="$(realpath --relative-to="${ROOT}" "${OUT}/tests")"
cd "${ROOT}"
for t in "$@"; do
    if [[ "$t" == avm1_* ]]; then
        # build_child_probe.sh keeps the C it finds: make it anew
        mkdir -p "${OUT}/gen_$t"
        SWF_KEEP_BUILD_DIR="${OUT}/gen_$t" python3 ruffle-tests/verify_output.py --tests-dir="${TESTS}" --test="$t" --recompile >/dev/null
        OUT_ROOT="${OUT}" bash tools/browser-test/child_probe/build_child_probe.sh "$t" "${TESTS}"
    else
        python3 ruffle-tests/verify_output.py --tests-dir="${TESTS}" --test="$t" --recompile >/dev/null
        AVM2_OUT_DIR="${OUT}/web/$t" bash SWFRecomp/scripts/build_wasm_avm2.sh "$t" "${OUT}/tests/$t"
        sed "s/{{TEST_NAME}}/$t/g" SWFRecomp/wasm_wrappers/index_template_graphics.html > "${OUT}/web/$t/index.html"
    fi
done
