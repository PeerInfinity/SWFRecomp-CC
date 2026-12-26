#!/bin/bash
# Usage: ./scripts/build_test.sh <test_name> [native|wasm] [--clean] [--graphics]
# Example: ./scripts/build_test.sh trace_swf_4 wasm
# Example: ./scripts/build_test.sh trace_swf_4 native --clean
# Example: ./scripts/build_test.sh graphics/three_boxes wasm --graphics

set -e

# Parse arguments
TEST_NAME=$1
TARGET=${2:-wasm}              # Default: wasm
CLEAN_FLAG=false
GRAPHICS_FLAG=false

# Check for flags in any position
for arg in "$@"; do
    if [ "$arg" = "--clean" ]; then
        CLEAN_FLAG=true
    fi
    if [ "$arg" = "--graphics" ]; then
        GRAPHICS_FLAG=true
    fi
done

# If TARGET is a flag, set it to default and enable the flag
if [ "$TARGET" = "--clean" ]; then
    TARGET="wasm"
    CLEAN_FLAG=true
elif [ "$TARGET" = "--graphics" ]; then
    TARGET="wasm"
    GRAPHICS_FLAG=true
fi

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SWFRECOMP_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
TEST_DIR="${SWFRECOMP_ROOT}/tests/${TEST_NAME}"
BUILD_DIR="${TEST_DIR}/build/${TARGET}"
# Use basename for output filenames (handles paths like graphics/three_boxes)
OUTPUT_NAME="$(basename "$TEST_NAME")"

# Validate inputs
if [ -z "$TEST_NAME" ]; then
    echo "Error: Test name required"
    echo "Usage: $0 <test_name> [native|wasm] [--clean]"
    exit 1
fi

if [ ! -d "$TEST_DIR" ]; then
    echo "Error: Test directory not found: $TEST_DIR"
    exit 1
fi

# Regenerate test.swf if --clean is set and generation script exists
if [ "$CLEAN_FLAG" = true ]; then
    echo "Clean mode: checking for SWF generation script..."

    # Look for common SWF generation script names
    for script in create_test_swf.py generate_swf.py make_test.py create_swf.py; do
        if [ -f "${TEST_DIR}/${script}" ]; then
            echo "Found ${script}, regenerating test.swf..."
            cd "${TEST_DIR}"
            python3 "${script}"
            if [ -f "test.swf" ]; then
                echo "✅ test.swf regenerated successfully"
                break
            else
                echo "⚠️  Warning: ${script} ran but test.swf was not created"
            fi
        fi
    done
fi

# Generate test.swf if it doesn't exist
if [ ! -f "${TEST_DIR}/test.swf" ]; then
    echo "test.swf not found, checking for generation script..."

    # Look for common SWF generation script names
    for script in create_test_swf.py generate_swf.py make_test.py create_swf.py; do
        if [ -f "${TEST_DIR}/${script}" ]; then
            echo "Found ${script}, generating test.swf..."
            cd "${TEST_DIR}"
            python3 "${script}"
            if [ -f "test.swf" ]; then
                echo "✅ test.swf generated successfully"
                break
            else
                echo "⚠️  Warning: ${script} ran but test.swf was not created"
            fi
        fi
    done

    # Final check
    if [ ! -f "${TEST_DIR}/test.swf" ]; then
        echo "Error: test.swf not found and no generation script available"
        echo "Expected either:"
        echo "  - ${TEST_DIR}/test.swf (SWF file)"
        echo "  - ${TEST_DIR}/create_test_swf.py (generation script)"
        exit 1
    fi
fi

# Clean generated files if --clean flag is set
if [ "$CLEAN_FLAG" = true ]; then
    echo "Cleaning generated files..."
    rm -rf "${TEST_DIR}/RecompiledScripts"
    rm -rf "${TEST_DIR}/RecompiledTags"
fi

# Stale generated C: the generated code is an ABI with the runtime headers
# (e.g. 17ba3090d moved font_N_advances[] from s16 to s32), so a cache emitted by
# an older recompiler fails to compile -- or worse, links against a changed
# contract. Regenerate whenever the recompiler binary, test.swf or config.toml
# is newer than the cache's stamp. A cache without a stamp (pre-dates this
# check) is regenerated once. SWF_REUSE_RECOMPILED=1 keeps any existing cache.
RECOMP_STAMP="${TEST_DIR}/RecompiledScripts/.recomp_stamp"
if [ -d "${TEST_DIR}/RecompiledScripts" ] && [ "${SWF_REUSE_RECOMPILED:-0}" != "1" ]; then
    STALE_REASON=""
    if [ ! -f "$RECOMP_STAMP" ]; then
        STALE_REASON="no stamp"
    else
        for dep in "${SWFRECOMP_ROOT}/build/SWFRecomp" "${TEST_DIR}/test.swf" "${TEST_DIR}/config.toml"; do
            if [ -e "$dep" ] && [ "$dep" -nt "$RECOMP_STAMP" ]; then
                STALE_REASON="$(basename "$dep") is newer"
                break
            fi
        done
    fi
    if [ -n "$STALE_REASON" ]; then
        echo "Generated C is stale (${STALE_REASON}); regenerating..."
        rm -rf "${TEST_DIR}/RecompiledScripts" "${TEST_DIR}/RecompiledTags"
    fi
fi

# Run SWFRecomp if needed
if [ ! -d "${TEST_DIR}/RecompiledScripts" ]; then
    echo "Running SWFRecomp..."
    cd "${TEST_DIR}"
    # Run with memory limit (4GB) to prevent runaway recompilation from crashing WSL.
    # Stack unlimited because interpretShape's johnson cycle walker is recursive
    # and SWFs with very deep paths (e.g. Duck Life 3) blow the default 8 MB stack.
    bash -c 'ulimit -v 4194304; ulimit -s unlimited; exec "$@"' -- "${SWFRECOMP_ROOT}/build/SWFRecomp" config.toml
    [ -d "${TEST_DIR}/RecompiledScripts" ] && touch "$RECOMP_STAMP"
fi

# Setup build directory
echo "Setting up build directory..."
rm -rf "${BUILD_DIR}"
mkdir -p "${BUILD_DIR}"

# Setup paths to SWFModernRuntime (sibling directory)
SWFMODERN_ROOT="${SWFRECOMP_ROOT}/../SWFModernRuntime"
SWFMODERN_SRC="${SWFMODERN_ROOT}/src"
SWFMODERN_INC="${SWFMODERN_ROOT}/include"

# Verify SWFModernRuntime exists
if [ ! -d "$SWFMODERN_ROOT" ]; then
    echo "Error: SWFModernRuntime not found at: $SWFMODERN_ROOT"
    echo "Expected directory structure:"
    echo "  /path/to/projects/SWFRecomp/"
    echo "  /path/to/projects/SWFModernRuntime/"
    exit 1
fi

# Copy main.c wrapper (works for both WASM and native NO_GRAPHICS builds)
cp "${SWFRECOMP_ROOT}/wasm_wrappers/main.c" "${BUILD_DIR}/"

if [ "$TARGET" == "wasm" ]; then
    # Generate redirect stub that points to the dynamic demo page
    # Relative path depends on nesting depth: trace = ../../, graphics = ../../../
    if [ "$GRAPHICS_FLAG" = true ]; then
        DEMO_REL="../../../demo.html?test=${TEST_NAME}"
    else
        DEMO_REL="../../demo.html?test=${TEST_NAME}"
    fi
    cat > "${BUILD_DIR}/index.html" <<REDIRECT_EOF
<!DOCTYPE html>
<html><head>
<noscript><meta http-equiv="refresh" content="0;url=${DEMO_REL}"></noscript>
<script>
var q = new URLSearchParams(location.search), keep = '';   // the settings of edge_switch.js
['edges', 'scene', 'blend', 'button_events'].forEach(function(k) { if (q.get(k)) keep += '&' + k + '=' + encodeURIComponent(q.get(k)); });
window.location.replace('${DEMO_REL}' + keep);
</script>
</head><body>Redirecting...</body></html>
REDIRECT_EOF
fi

# Copy SWFModernRuntime source files
echo "Copying SWFModernRuntime sources..."
cp "${SWFMODERN_SRC}/actionmodern/action.c" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/actionmodern/variables.c" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/actionmodern/object.c" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/actionmodern/math.c" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/actionmodern/date.c" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/actionmodern/timer.c" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/actionmodern/registered_class.c" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/actionmodern/avm1_amf.c" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/actionmodern/unicode_case_tables.h" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/utils.c" "${BUILD_DIR}/"
cp "${SWFMODERN_SRC}/amf_packet.c" "${BUILD_DIR}/"

# Archipelago Rando class (opt-in via WITH_AP=1). rando.c is a no-op stub
# unless compiled with -DWITH_AP. The backend impl differs by target:
#   native → rando_ap.cpp     (C++ shim over APCpp; g++-compiled in the link step)
#   wasm   → rando_ap_wasm.c  (EM_JS → archipelago.js; compiled by emcc *.c)
# Exactly one is copied so the rando_ap.h symbols aren't doubly defined. See
# SWFRecompDocs/plans/archipelago-randomizer-integration.md (+ phase2 doc).
if [ "${WITH_AP:-}" = "1" ] || [ "${WITH_AP:-}" = "true" ]; then
    cp "${SWFMODERN_SRC}/actionmodern/rando.c" "${BUILD_DIR}/"
    if [ "$TARGET" == "wasm" ]; then
        cp "${SWFMODERN_SRC}/actionmodern/rando_ap_wasm.c" "${BUILD_DIR}/"
    else
        cp "${SWFMODERN_SRC}/actionmodern/rando_ap.cpp" "${BUILD_DIR}/"
    fi
fi

if [ "$GRAPHICS_FLAG" = true ]; then
    echo "Using GRAPHICS mode (WebGPU) for ${TARGET} build..."
    cp "${SWFMODERN_SRC}/actionmodern/action_queue.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/actionmodern/sprite_frame_scripts.c" "${BUILD_DIR}/"
    # Image/video decoders. The graphics branch used to omit these while the
    # NO_GRAPHICS branch copied them, and it linked only because nothing in the
    # browser build REACHED them: wasm-ld drops an unreferenced function along
    # with its callees, and `actionFirePendingDirectLoads` — the only caller of
    # decodeAndAttachImageToMC on this path — was unreachable while swf.c's
    # loaded-movie drains were OFFSCREEN_RENDER-only. Giving browser-WASM those
    # drains (2026-09-04) made it reachable and the link failed on
    # `undefined symbol: decodeAndAttachImageToMC`. Every other browser-graphics
    # build script (bundle/build.sh, build_graphics_host.sh, build_wasm_avm2.sh)
    # already carries all three; this list was the odd one out.
    cp "${SWFMODERN_SRC}/actionmodern/image_decode.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/actionmodern/video_codec.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/stb_image_impl.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_ROOT}/lib/stb/stb_image.h" "${BUILD_DIR}/"
    cp "${SWFMODERN_ROOT}/lib/stb/stb_image_write.h" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/swf.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/tag.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/tag_stubs.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/ng_shared.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/avm2/avm2_cpu_raster.c" "${BUILD_DIR}/"  # AVM1 draw() timeline arm
    cp "${SWFMODERN_SRC}/actionmodern/avm1_filter_kernels.c" "${BUILD_DIR}/"  # AVM1 applyFilter (s27)
    cp "${SWFMODERN_SRC}/avm2/avm2_bitmap.c" "${BUILD_DIR}/avm2_bitmap_kernels.inc"  # its kernel source, not globbed
    cp "${SWFMODERN_SRC}/libswf/hit_test.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/shape_hit_test.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/graphics_stubs.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/rendering/render_webgpu.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/audio/audio.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/audio/audio_output_web.c" "${BUILD_DIR}/"
else
    echo "Using NO_GRAPHICS mode for ${TARGET} build..."
    cp "${SWFMODERN_SRC}/actionmodern/action_queue.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/actionmodern/sprite_frame_scripts.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/actionmodern/image_decode.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/actionmodern/video_codec.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/stb_image_impl.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_ROOT}/lib/stb/stb_image.h" "${BUILD_DIR}/"
    cp "${SWFMODERN_ROOT}/lib/stb/stb_image_write.h" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/swf_core.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/tag.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/tag_stubs.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/shape_hit_test.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/libswf/ng_shared.c" "${BUILD_DIR}/"
    cp "${SWFMODERN_SRC}/avm2/avm2_cpu_raster.c" "${BUILD_DIR}/"  # AVM1 draw() timeline arm
    cp "${SWFMODERN_SRC}/actionmodern/avm1_filter_kernels.c" "${BUILD_DIR}/"  # AVM1 applyFilter (s27)
    cp "${SWFMODERN_SRC}/avm2/avm2_bitmap.c" "${BUILD_DIR}/avm2_bitmap_kernels.inc"  # its kernel source, not globbed
    cp "${SWFMODERN_SRC}/libswf/hit_test.c" "${BUILD_DIR}/"
fi

# Copy hashmap library (required for variable storage)
cp "${SWFMODERN_ROOT}/lib/c-hashmap/map.c" "${BUILD_DIR}/"

# Copy o1heap library (required for memory management)
cp "${SWFMODERN_ROOT}/lib/o1heap/o1heap.c" "${BUILD_DIR}/"
cp "${SWFMODERN_ROOT}/lib/o1heap/o1heap.h" "${BUILD_DIR}/"

# Copy libtess2 tessellation library (required by action.c)
LIBTESS2_DIR="${SWFMODERN_ROOT}/third_party/libtess2"
if [ -d "${LIBTESS2_DIR}" ]; then
    cp "${LIBTESS2_DIR}"/*.c "${BUILD_DIR}/" 2>/dev/null || true
    cp "${LIBTESS2_DIR}"/*.h "${BUILD_DIR}/" 2>/dev/null || true
fi

# Copy heap memory manager
cp "${SWFMODERN_SRC}/memory/heap.c" "${BUILD_DIR}/"
mkdir -p "${BUILD_DIR}/memory"
cp "${SWFMODERN_INC}/memory/heap.h" "${BUILD_DIR}/memory/"

# Copy generated files from SWFRecomp
echo "Copying generated files..."
cp "${TEST_DIR}/RecompiledScripts"/*.c "${BUILD_DIR}/" 2>/dev/null || true
cp "${TEST_DIR}/RecompiledScripts"/*.h "${BUILD_DIR}/" 2>/dev/null || true
cp "${TEST_DIR}/RecompiledTags"/*.c "${BUILD_DIR}/" 2>/dev/null || true
cp "${TEST_DIR}/RecompiledTags"/*.h "${BUILD_DIR}/" 2>/dev/null || true

# Copy test harness if present (per-test custom C code)
EXTRA_DEFINES=""
if [ -f "${TEST_DIR}/test_harness.c" ]; then
    cp "${TEST_DIR}/test_harness.c" "${BUILD_DIR}/"
    EXTRA_DEFINES="-DHAS_TEST_HARNESS"
    echo "Found test_harness.c"
fi

# Archipelago (WITH_AP): define WITH_AP for both targets; for wasm, stage the
# JS bridge + vendored archipelago.js next to the build output so the demo page
# can load them. See SWFRecompDocs/plans/archipelago-phase2-wasm-bridge.md.
if [ "${WITH_AP:-}" = "1" ] || [ "${WITH_AP:-}" = "true" ]; then
    EXTRA_DEFINES="${EXTRA_DEFINES} -DWITH_AP"
    if [ "$TARGET" == "wasm" ]; then
        cp "${SWFRECOMP_ROOT}/wasm_wrappers/rando/archipelago.js" "${BUILD_DIR}/"
        cp "${SWFRECOMP_ROOT}/wasm_wrappers/rando/rando_bridge.js" "${BUILD_DIR}/"
        cp "${SWFRECOMP_ROOT}/wasm_wrappers/rando/rando_panel.js" "${BUILD_DIR}/"
    fi
fi

# Stage the __swfBridge contract shim for wasm builds. It is inert unless the
# page's HTML loads it AND thereby exposes window.__swfBridge (the C-side EI
# bridge handler is gated on that), so staging it for every wasm build is safe
# and changes nothing for demos that don't use it. The Mode-1 Archipelago
# substrate (swfbridge_toy + the recompiled-game page) opts in by loading it.
# See SWFRecomp/wasm_wrappers/swf_bridge.js.
if [ "$TARGET" == "wasm" ] && [ -f "${SWFRECOMP_ROOT}/wasm_wrappers/swf_bridge.js" ]; then
    cp "${SWFRECOMP_ROOT}/wasm_wrappers/swf_bridge.js" "${BUILD_DIR}/"
fi

# Copy display bridge if present in test dir or wasm_wrappers
DISPLAY_BRIDGE=false
if [ -f "${TEST_DIR}/display_bridge.c" ]; then
    cp "${TEST_DIR}/display_bridge.c" "${BUILD_DIR}/"
    EXTRA_DEFINES="${EXTRA_DEFINES} -DHAS_DISPLAY_BRIDGE"
    DISPLAY_BRIDGE=true
    echo "Found display_bridge.c (test dir)"
elif [ -f "${SWFRECOMP_ROOT}/wasm_wrappers/display_bridge.c" ]; then
    cp "${SWFRECOMP_ROOT}/wasm_wrappers/display_bridge.c" "${BUILD_DIR}/"
    EXTRA_DEFINES="${EXTRA_DEFINES} -DHAS_DISPLAY_BRIDGE"
    DISPLAY_BRIDGE=true
    echo "Found display_bridge.c (wasm_wrappers)"
fi

# Build
if [ "$TARGET" == "wasm" ]; then
    echo "Building WASM with SWFModernRuntime..."

    # Check if emcc is available
    if ! command -v emcc &> /dev/null; then
        echo "Error: Emscripten (emcc) not found!"
        echo "Run: source scripts/setup_build_env.sh"
        echo "  or: source emsdk/emsdk_env.sh"
        exit 1
    fi

    cd "${BUILD_DIR}"

    # wasm-ld guard: a call through an undeclared (implicit int) prototype whose
    # definition returns something else links as a "function signature mismatch"
    # stub that traps at run time -- silently, the frame loop just stops
    # (s27: ng_rootDLLeave, 78fee9e13 -> eaa3e70f7). A clean browser link has zero
    # wasm-ld warnings, so any warning fails the build. SWF_WASM_LD_WARN_OK=1 opts out.
    WASM_LD_GUARD=(-Wl,--fatal-warnings); [ "${SWF_WASM_LD_WARN_OK:-0}" = "1" ] && WASM_LD_GUARD=()

    # Build exported functions list
    # ng_ime_compose_set / ng_ime_commit_set are called from JS-side
    # composition listeners registered by ng_register_ime_listeners.
    # _swf_ei_call_internal: host->AS ExternalInterface inward bridge (addCallback
    # direction; used by the memory-poke / readState style). KEEPALIVE in main.c.
    EXPORTED_FUNCS='["_main","_runSWF","_audio_fill_buffer","_swf_ei_call_internal","_ng_ime_compose_set","_ng_ime_commit_set"]'
    if [ "$DISPLAY_BRIDGE" = true ]; then
        EXPORTED_FUNCS='["_main","_runSWF","_audio_fill_buffer","_getDisplayListJSON","_getSpriteChildrenJSON","_setObjectTransform","_swf_ei_call_internal","_ng_ime_compose_set","_ng_ime_commit_set"]'
        # The dbgCapture* framebuffer-readback debug exports only exist in graphics
        # WASM builds (USE_WEBGPU); exporting them in a NO_GRAPHICS build would fail
        # with "undefined exported symbol".
        if [ "$GRAPHICS_FLAG" = true ]; then
            EXPORTED_FUNCS='["_main","_runSWF","_audio_fill_buffer","_getDisplayListJSON","_getSpriteChildrenJSON","_setObjectTransform","_dbgCapturePNG","_dbgCaptureReady","_dbgCaptureData","_dbgCaptureWidth","_dbgCaptureHeight","_dbgSetFrameCapMs","_swf_ei_call_internal","_ng_ime_compose_set","_ng_ime_commit_set"]'
        fi
    fi

    # STACK_SIZE=8MB on both wasm builds: emscripten's default stack is only
    # 64KB and recompiled AVM1 functions carry multi-KB ActionVar frames — a
    # ~6-deep enterFrame dispatch chain already overflows it. The overflow
    # writes below the stack into dlmalloc-managed linear memory (no guard
    # pages in wasm), corrupting chunk metadata; the page later hard-hangs
    # busy-looping inside $malloc (ASYNCIFY allocateData). 8MB matches the
    # native default ulimit, where the same code has always been fine.
    # Root-caused 2026-06-11 via -sMALLOC=emmalloc-memvalidate +
    # -sSTACK_OVERFLOW_CHECK=2 on the DJ level-loader repro.
    if [ "$GRAPHICS_FLAG" = true ]; then
        # Edges: the build holds both ways of drawing them, and the page a switch
        # (edge_switch.js). SWF_EDGE_SWITCH=0 = only the graphics card's smoothing. The
        # generated C needs the define too: the outlines in it are for the scan.
        EDGE_DEFINES=(-DHIGH_SCAN=2); EDGE_LINK=(--pre-js "${SWFRECOMP_ROOT}/wasm_wrappers/edge_switch.js")
        if [ "${SWF_EDGE_SWITCH:-1}" = "0" ]; then EDGE_DEFINES=(); EDGE_LINK=(); fi
        emcc \
            *.c \
            -DUSE_WEBGPU \
            "${EDGE_DEFINES[@]}" "${EDGE_LINK[@]}" \
            ${EXTRA_DEFINES} \
            --use-port=emdawnwebgpu \
            -Wno-error=implicit-function-declaration \
            "${WASM_LD_GUARD[@]}" \
            -sUSE_ZLIB=1 \
            -I. \
            -I"${SWFMODERN_INC}" \
            -I"${SWFMODERN_INC}/actionmodern" \
            -I"${SWFMODERN_INC}/libswf" \
            -I"${SWFMODERN_INC}/memory" \
            -I"${SWFMODERN_INC}/rendering" \
            -I"${SWFMODERN_INC}/audio" \
            -I"${SWFMODERN_ROOT}/lib/c-hashmap" \
            -o "${OUTPUT_NAME}.js" \
            -s WASM=1 \
            -s EXPORTED_FUNCTIONS="${EXPORTED_FUNCS}" \
            -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap","HEAPF32","HEAPU8"]' \
            -s ALLOW_MEMORY_GROWTH=1 \
            -s INITIAL_MEMORY=256MB \
            -s STACK_SIZE=8MB \
            -sASYNCIFY \
            -sASYNCIFY_STACK_SIZE=65536 \
            -O2 -fno-strict-aliasing
    else
        emcc \
            *.c \
            -DNO_GRAPHICS \
            ${EXTRA_DEFINES} \
            "${WASM_LD_GUARD[@]}" \
            -sUSE_ZLIB=1 \
            -I. \
            -I"${SWFMODERN_INC}" \
            -I"${SWFMODERN_INC}/actionmodern" \
            -I"${SWFMODERN_INC}/libswf" \
            -I"${SWFMODERN_INC}/memory" \
            -I"${SWFMODERN_ROOT}/lib/c-hashmap" \
            -o "${OUTPUT_NAME}.js" \
            -s WASM=1 \
            -s EXPORTED_FUNCTIONS='["_main","_runSWF"]' \
            -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap"]' \
            -s ALLOW_MEMORY_GROWTH=1 \
            -s INITIAL_MEMORY=24MB \
            -s STACK_SIZE=8MB \
            -O2 -fno-strict-aliasing
    fi

    echo ""
    echo "✅ WASM build complete!"
    echo "Output: ${BUILD_DIR}/${OUTPUT_NAME}.wasm"
    echo ""
    echo "To test:"
    echo "  cd ${BUILD_DIR}"
    echo "  python3 -m http.server 8000"
    echo "  Open http://localhost:8000/index.html"

else
    echo "Building native with SWFModernRuntime..."
    cd "${BUILD_DIR}"

    NATIVE_GRAPHICS_FLAGS=""
    NATIVE_EXTRA_INCLUDES=""
    NATIVE_EXTRA_LIBS=""
    if [ "$GRAPHICS_FLAG" = true ]; then
        NATIVE_GRAPHICS_FLAGS="-DUSE_WEBGPU -I${SWFMODERN_INC}/rendering -I${SWFMODERN_INC}/audio"
    else
        NATIVE_GRAPHICS_FLAGS="-DNO_GRAPHICS"
    fi

    # Archipelago (opt-in via WITH_AP=1): pre-compile the C++ shim with g++ and
    # link the prebuilt APCpp static libs. See the archipelago plan doc.
    AP_OBJS=""
    if [ "${WITH_AP:-}" = "1" ] || [ "${WITH_AP:-}" = "true" ]; then
        AP_ROOT="${AP_ROOT:-$HOME/CC/APCpp}"
        AP_BUILD="${AP_ROOT}/build"
        if [ ! -f "${AP_BUILD}/libAPCpp-static.a" ]; then
            echo "Error: APCpp not built at ${AP_BUILD}"
            echo "Build it: cmake -S ${AP_ROOT} -B ${AP_BUILD} -DCMAKE_BUILD_TYPE=Release && cmake --build ${AP_BUILD} -j"
            exit 1
        fi
        echo "Compiling APCpp shim (rando_ap.cpp) with g++..."
        g++ -c rando_ap.cpp \
            -std=c++11 -DWITH_AP \
            -I"${AP_ROOT}" \
            -I"${AP_ROOT}/jsoncpp/include" \
            -I"${SWFMODERN_INC}" \
            -I"${SWFMODERN_INC}/actionmodern" \
            -I"${SWFMODERN_INC}/memory" \
            -o rando_ap.o
        AP_OBJS="rando_ap.o"
        NATIVE_GRAPHICS_FLAGS="$NATIVE_GRAPHICS_FLAGS -DWITH_AP -I${AP_ROOT}"
        NATIVE_EXTRA_LIBS="$NATIVE_EXTRA_LIBS \
            ${AP_BUILD}/libAPCpp-static.a \
            ${AP_BUILD}/IXWebSocket/libixwebsocket.a \
            ${AP_BUILD}/lib/libjsoncpp.a \
            -lz -lssl -lcrypto -lpthread -lstdc++"
    fi

    gcc \
        *.c $AP_OBJS \
        $NATIVE_GRAPHICS_FLAGS \
        -D_POSIX_C_SOURCE=199309L \
        -I. \
        -I"${SWFMODERN_INC}" \
        -I"${SWFMODERN_INC}/actionmodern" \
        -I"${SWFMODERN_INC}/libswf" \
        -I"${SWFMODERN_INC}/memory" \
        -I"${SWFMODERN_ROOT}/lib/c-hashmap" \
        $NATIVE_EXTRA_INCLUDES \
        -Wall \
        -Wno-unused-variable \
        -std=c17 \
        -fno-strict-aliasing \
        -o "${OUTPUT_NAME}" \
        -lm $NATIVE_EXTRA_LIBS

    echo ""
    echo "✅ Native build complete!"
    echo "Output: ${BUILD_DIR}/${OUTPUT_NAME}"
    echo ""
    echo "To run:"
    echo "  ${BUILD_DIR}/${TEST_NAME}"
fi
