#!/bin/bash
# guest_extern_data_scan.sh FIXTURE_DIR [FIXTURE_DIR...]
#
# Static guard for the in-browser recompiler's guest module (2026-12-02).
# The guest imports runtime FUNCTIONS from the graphics host, but an `extern`
# DATA symbol that SWFRecomp/wasm_wrappers/bridge_globals.h does not bridge
# links to address 0 there. That is how `this` in an AVM1 onEnterFrame handler
# read garbage and the handler fired every frame (repo-cleanup-plan.md §26).
#
# Compiles each fixture's generated C (RecompiledScripts/ + RecompiledTags/,
# so run verify_output.py --test=NAME first) the way docs/recompiler/
# pipeline_graphics.js does (-DDYNAMIC_GUEST, same patches), then lists the
# undefined data symbols the guest itself does not define. Exit 1 if any.
# Needs emsdk (emsdk/emsdk_env.sh). Cheap: a few seconds per fixture.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
R="$ROOT/SWFModernRuntime"; W="$ROOT/SWFRecomp/wasm_wrappers"; B="$ROOT/emsdk/upstream/bin"
source "$ROOT/emsdk/emsdk_env.sh" >/dev/null 2>&1
bad=0
for fx in "$@"; do
	fx="$(cd "$fx" && pwd)"
	tmp="$(mktemp -d)"
	cp "$fx"/RecompiledScripts/* "$tmp"/ 2>/dev/null
	cp "$fx"/RecompiledTags/* "$tmp"/ 2>/dev/null
	cp "$W"/bridge_globals.[ch] "$W"/guest_main_graphics.c "$tmp"/
	(
		cd "$tmp" || exit 2
		for f in *.c; do
			# the same extern strips as pipeline_graphics.js patchGeneratedSource()
			sed -i -E 's/extern\s+ActionVar\s+g_override_this\s*;//; s/extern\s+int\s+(g_override_this_set|quit_swf|catch_up_mode|g_tag_skip_mode)\s*;//' "$f"
			emcc -c "$f" -o "${f%.c}.o" -DDYNAMIC_GUEST -std=gnu2x -include string.h -include strings.h \
				-I. -I"$R/include" -I"$R/include/actionmodern" -I"$R/include/libswf" -I"$R/include/memory" \
				-I"$R/lib/c-hashmap" -I"$R/lib/o1heap" -I"$R/src/actionmodern" -O1 -w -fno-strict-aliasing || exit 2
		done
		"$B/llvm-objdump" -t ./*.o | grep UND | grep -v " F " | awk '{print $NF}' | sort -u > und.txt
		"$B/llvm-objdump" -t ./*.o | grep -v UND | awk '{print $NF}' | sort -u > def.txt
		comm -23 und.txt def.txt | grep -vxE '__indirect_function_table|__stack_pointer' > missing.txt
	)
	if [ -s "$tmp/missing.txt" ]; then
		echo "FAIL $(basename "$fx"): unbridged extern data in the guest: $(tr '\n' ' ' < "$tmp/missing.txt")"
		bad=1
	else
		echo "ok   $(basename "$fx")"
	fi
	rm -rf "$tmp"
done
exit $bad
