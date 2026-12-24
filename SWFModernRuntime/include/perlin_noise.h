// Perlin noise for BitmapData.perlinNoise, shared by AVM1 (action.c) and AVM2
// (avm2_bitmap.c). Header only: every build takes the whole include directory.
#ifndef PERLIN_NOISE_H
#define PERLIN_NOISE_H

#include <math.h>
#include <stdint.h>

// ============================================================================
// Perlin Noise — port of W3C SVG feTurbulence reference implementation
// (via Ruffle core/src/bitmap/turbulence.rs, Turbulence::turbulence incl. its octave_offsets).
// See: https://www.w3.org/TR/SVG11/filters.html#feTurbulenceElement
// Notice carried over from Ruffle's turbulence.rs:
//   Copyright © 2015 W3C® (MIT, ERCIM, Keio, Beihang).
//   This software or document includes material copied from or derived
//   from https://www.w3.org/TR/SVG11/filters.html#feTurbulenceElement.
// ============================================================================

#define PERLIN_B_SIZE 0x100
#define PERLIN_BM     0xFF
#define PERLIN_N_VAL  0x1000

typedef struct {
    int lattice_selector[PERLIN_B_SIZE + PERLIN_B_SIZE + 2];
    double gradient[4][PERLIN_B_SIZE + PERLIN_B_SIZE + 2][2];
} PerlinState;

typedef struct {
    int width;
    int height;
    int wrap_x;
    int wrap_y;
} PerlinStitchInfo;

static int64_t perlin_setup_seed(int64_t seed)
{
    if (seed <= 0) seed = -(seed % (2147483647LL - 1)) + 1;
    if (seed > 2147483647LL - 1) seed = 2147483647LL - 1;
    return seed;
}

static int64_t perlin_random(int64_t seed)
{
    int64_t result = 16807LL * (seed % 127773LL) - 2836LL * (seed / 127773LL);
    if (result <= 0) result += 2147483647LL;
    return result;
}

static void perlin_init(PerlinState* state, int64_t seed)
{
    seed = perlin_setup_seed(seed);
    for (int k = 0; k < 4; k++) {
        for (int i = 0; i < PERLIN_B_SIZE; i++) {
            state->lattice_selector[i] = i;
            for (int j = 0; j < 2; j++) {
                seed = perlin_random(seed);
                state->gradient[k][i][j] =
                    (double)((seed % (PERLIN_B_SIZE + PERLIN_B_SIZE)) - PERLIN_B_SIZE) / (double)PERLIN_B_SIZE;
            }
            double s = sqrt(state->gradient[k][i][0] * state->gradient[k][i][0] +
                            state->gradient[k][i][1] * state->gradient[k][i][1]);
            state->gradient[k][i][0] /= s;
            state->gradient[k][i][1] /= s;
        }
    }
    for (int i = PERLIN_B_SIZE - 1; i >= 1; i--) {
        int kv = state->lattice_selector[i];
        seed = perlin_random(seed);
        int j = (int)(seed % PERLIN_B_SIZE);
        state->lattice_selector[i] = state->lattice_selector[j];
        state->lattice_selector[j] = kv;
    }
    for (int i = 0; i < PERLIN_B_SIZE + 2; i++) {
        state->lattice_selector[PERLIN_B_SIZE + i] = state->lattice_selector[i];
        for (int k = 0; k < 4; k++) {
            state->gradient[k][PERLIN_B_SIZE + i][0] = state->gradient[k][i][0];
            state->gradient[k][PERLIN_B_SIZE + i][1] = state->gradient[k][i][1];
        }
    }
}

static double perlin_noise2(const PerlinState* state, int channel, double vx, double vy,
                            int do_stitch, const PerlinStitchInfo* si)
{
    double t;
    int bx0, bx1, by0, by1;
    double rx0, rx1, ry0, ry1;

    t = vx + (double)PERLIN_N_VAL;
    bx0 = (int)t;
    bx1 = bx0 + 1;
    rx0 = t - (double)((int)t);
    rx1 = rx0 - 1.0;

    t = vy + (double)PERLIN_N_VAL;
    by0 = (int)t;
    by1 = by0 + 1;
    ry0 = t - (double)((int)t);
    ry1 = ry0 - 1.0;

    if (do_stitch && si) {
        if (bx0 >= si->wrap_x) bx0 -= si->width;
        if (bx1 >= si->wrap_x) bx1 -= si->width;
        if (by0 >= si->wrap_y) by0 -= si->height;
        if (by1 >= si->wrap_y) by1 -= si->height;
    }

    bx0 &= PERLIN_BM;
    bx1 &= PERLIN_BM;
    by0 &= PERLIN_BM;
    by1 &= PERLIN_BM;

    int i = state->lattice_selector[bx0];
    int j = state->lattice_selector[bx1];
    int b00 = state->lattice_selector[i + by0];
    int b10 = state->lattice_selector[j + by0];
    int b01 = state->lattice_selector[i + by1];
    int b11 = state->lattice_selector[j + by1];

    double sx = rx0 * rx0 * (3.0 - 2.0 * rx0);  // s_curve
    double sy = ry0 * ry0 * (3.0 - 2.0 * ry0);

    const double* q;
    double u, v, a, b;

    q = state->gradient[channel][b00];
    u = rx0 * q[0] + ry0 * q[1];
    q = state->gradient[channel][b10];
    v = rx1 * q[0] + ry0 * q[1];
    a = u + sx * (v - u);  // lerp

    q = state->gradient[channel][b01];
    u = rx0 * q[0] + ry1 * q[1];
    q = state->gradient[channel][b11];
    v = rx1 * q[0] + ry1 * q[1];
    b = u + sx * (v - u);  // lerp

    return a + sy * (b - a);  // lerp
}

static double perlin_turbulence(const PerlinState* state, int color_channel,
                                double px, double py,
                                double base_freq_x, double base_freq_y,
                                int num_octaves, int fractal_sum, int do_stitch,
                                double tile_w, double tile_h,
                                const double* offsets_x, const double* offsets_y)
{
    PerlinStitchInfo si = {0};
    double bf_x = base_freq_x, bf_y = base_freq_y;

    if (do_stitch) {
        if (bf_x != 0.0) {
            double lo = floor(tile_w * bf_x) / tile_w;
            double hi = ceil(tile_w * bf_x) / tile_w;
            bf_x = (bf_x / lo < hi / bf_x) ? lo : hi;
        }
        if (bf_y != 0.0) {
            // FP32 uses bf_y here; Ruffle copies the SVG-spec typo (bf_x).
            // avm1/bitmap_data_thorough/perlinNoise (objLooksLikeNum, 80, stitch).
            double lo = floor(tile_h * bf_y) / tile_h;
            double hi = ceil(tile_h * bf_y) / tile_h;
            bf_y = (bf_y / lo < hi / bf_y) ? lo : hi;
        }
        si.width  = (int)(tile_w * bf_x + 0.5);
        si.height = (int)(tile_h * bf_y + 0.5);
        si.wrap_x = (int)(0.0 * bf_x) + PERLIN_N_VAL + si.width;  // tile_pos = (0, 0)
        si.wrap_y = (int)(0.0 * bf_y) + PERLIN_N_VAL + si.height;
    }

    double sum = 0.0;
    double ratio = 1.0;
    for (int octave = 0; octave < num_octaves; octave++) {
        double ox = offsets_x ? offsets_x[octave] : 0.0;
        double oy = offsets_y ? offsets_y[octave] : 0.0;
        double vx = (px + ox) * bf_x * ratio;
        double vy = (py + oy) * bf_y * ratio;
        double noise = perlin_noise2(state, color_channel, vx, vy, do_stitch, &si);
        if (fractal_sum)
            sum += noise / ratio;
        else
            sum += fabs(noise) / ratio;
        ratio *= 2.0;
        if (do_stitch) {
            si.width *= 2;
            si.wrap_x = 2 * si.wrap_x - PERLIN_N_VAL;
            si.height *= 2;
            si.wrap_y = 2 * si.wrap_y - PERLIN_N_VAL;
        }
    }
    return sum;
}

// An octave adds at most 2^-n of the range, so none past this one can reach an
// 8-bit channel. It also bounds the offsets and the loop: scripts can pass 2^31.
#define PERLIN_MAX_OCTAVES 32

typedef struct {
    double base_x, base_y;
    int octaves;                 // 0..PERLIN_MAX_OCTAVES
    int64_t seed;
    int stitch, fractal, channels, gray;
    double width, height;        // the bitmap, i.e. the stitched tile
    double off_x[PERLIN_MAX_OCTAVES], off_y[PERLIN_MAX_OCTAVES];
} PerlinParams;

static uint8_t perlin_channel_byte(double noise, int fractal)
{
    double v = fractal ? ((noise * 255.0 + 255.0) + 0.5) / 2.0 : noise * 255.0 + 0.5;
    if (v < 0.0) v = 0.0;
    if (v > 255.0) v = 255.0;
    return (uint8_t)v;
}

// One pixel as 0xAARRGGBB, not premultiplied. The caller forces the alpha of an
// opaque bitmap.
static uint32_t perlin_pixel(const PerlinState* state, const PerlinParams* p, double px, double py)
{
    // FP32 treats a negative base like its magnitude (perlinNoise golden:
    // the baseX=-2 block == the baseX=2 block).
    double fx = (p->base_x == 0.0) ? 0.0 : 1.0 / fabs(p->base_x);
    double fy = (p->base_y == 0.0) ? 0.0 : 1.0 / fabs(p->base_y);
    #define PERLIN_AT(ch) perlin_turbulence(state, (ch), px, py, fx, fy, p->octaves, \
        p->fractal, p->stitch, p->width, p->height, p->off_x, p->off_y)
    double noise[4];
    if (p->gray) {
        noise[0] = noise[1] = noise[2] = PERLIN_AT(0);
        noise[3] = (p->channels & 8) ? PERLIN_AT(1) : 1.0;
    } else {
        int channel = 0;
        for (int c = 0; c < 4; c++) {
            noise[c] = (c == 3) ? 1.0 : -1.0;
            if (p->channels & (1 << c)) noise[c] = PERLIN_AT(channel++);
        }
    }
    #undef PERLIN_AT
    return ((uint32_t)perlin_channel_byte(noise[3], p->fractal) << 24)
         | ((uint32_t)perlin_channel_byte(noise[0], p->fractal) << 16)
         | ((uint32_t)perlin_channel_byte(noise[1], p->fractal) << 8)
         | (uint32_t)perlin_channel_byte(noise[2], p->fractal);
}

#endif // PERLIN_NOISE_H
