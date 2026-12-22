/* adx.c: ADX blocks to 16-bit samples and back, for tools/mod_sounds.py, which knows the files' headers.
 *
 *     adx decode CHANNELS CUTOFF RATE [LAST BEFORE_LAST]...     blocks on stdin, samples on stdout
 *     adx encode CHANNELS CUTOFF RATE                           samples on stdin, blocks on stdout
 *
 * A block is 18 bytes for 32 samples of a channel: a scale, then a 4-bit step for each sample. A sample is foretold from
 * the two before it, and the step times the scale is what the prediction missed (src/cri/adxdcd.c, src/cri/adxenc.c). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SAMPLES = 32, BYTES = 18, MAX_SCALE = 4096, SCALE_END = 0x8000 };

typedef struct Channel { int last, before; } Channel;

static int k0, k1;

static int clamp(int value)
{
    return value > 32767 ? 32767 : value < -32768 ? -32768 : value;
}

static int foretell(const Channel *c)
{
    return (k0 * c->last + k1 * c->before) >> 12;
}

static void push(Channel *c, int sample)
{
    c->before = c->last;
    c->last = sample;
}

/* The two factors, as ADX_GetCoefficient has them. */
static void coefficients(int cutoff, int rate)
{
    float a = sqrtf(2.0f) - cosf(((float)cutoff * (2.0f * 3.14159265f)) / (float)rate);
    float b = sqrtf(2.0f) - 1.0f;
    float pole = (a - sqrtf((a + b) * (a - b))) / b;

    k0 = (int)(2.0f * pole * 4096.0f);
    k1 = (int)(-pole * pole * 4096.0f);
}

static int decode(const unsigned char *block, Channel *c, short *out, int channels)
{
    int scale = block[0] << 8 | block[1], i;

    if (scale & SCALE_END) return 0;
    scale = (scale & 0x1fff) + 1;
    for (i = 0; i < SAMPLES; i++) {
        int step = i & 1 ? block[2 + i / 2] & 15 : block[2 + i / 2] >> 4;
        push(c, clamp(foretell(c) + (step > 7 ? step - 16 : step) * scale));
        out[i * channels] = (short)c->last;
    }
    return 1;
}

/* Writes the block with this scale and returns how far it is off, the squares added up. */
static double attempt(const short *in, int channels, Channel *c, int scale, unsigned char *block)
{
    double off = 0;
    int i;

    block[0] = (scale - 1) >> 8;
    block[1] = (scale - 1) & 255;
    memset(block + 2, 0, BYTES - 2);
    for (i = 0; i < SAMPLES; i++) {
        int wanted = in[i * channels], guess = foretell(c);
        int step = (int)floor((double)(wanted - guess) / scale + 0.5);
        step = step > 7 ? 7 : step < -8 ? -8 : step;
        push(c, clamp(guess + step * scale));
        block[2 + i / 2] |= (step & 15) << (i & 1 ? 0 : 4);
        off += (double)(wanted - c->last) * (wanted - c->last);
    }
    return off;
}

/* The scale that just reaches the largest miss, and a few around it, since the misses change with the steps taken. */
static void encode(const short *in, int channels, Channel *c, unsigned char *block)
{
    Channel ahead = *c, best_end = *c;
    unsigned char tried[BYTES];
    double best = -1;
    int most = 0, i;

    for (i = 0; i < SAMPLES; i++) {
        int missed = in[i * channels] - foretell(&ahead);
        push(&ahead, in[i * channels]);
        missed = missed < 0 ? (-missed + 7) / 8 : (missed + 6) / 7;
        if (missed > most) most = missed;
    }
    for (i = 6; i <= 10; i++) {
        int scale = most * i / 8;
        Channel end = *c;
        double off;

        scale = scale < 1 ? 1 : scale > MAX_SCALE ? MAX_SCALE : scale;
        off = attempt(in, channels, &end, scale, tried);
        if (best < 0 || off < best) {
            best = off;
            best_end = end;
            memcpy(block, tried, BYTES);
        }
    }
    *c = best_end;
}

int main(int argc, char **argv)
{
    Channel state[2] = {{0, 0}, {0, 0}};
    unsigned char blocks[2 * BYTES];
    short samples[2 * SAMPLES];
    int channels, c, i;

    if (argc < 5 || (channels = atoi(argv[2])) < 1 || channels > 2) return 2;
    coefficients(atoi(argv[3]), atoi(argv[4]));
    for (i = 5; i < argc && i < 5 + 2 * channels; i++) {
        if (i & 1) state[(i - 5) / 2].last = atoi(argv[i]);
        else state[(i - 5) / 2].before = atoi(argv[i]);
    }
    if (strcmp(argv[1], "decode") == 0) {
        while (fread(blocks, BYTES, channels, stdin) == (size_t)channels) {
            for (c = 0; c < channels; c++) {
                if (!decode(blocks + c * BYTES, &state[c], samples + c, channels)) return 0;
            }
            fwrite(samples, 2 * channels, SAMPLES, stdout);
        }
    } else {
        size_t held;
        while (memset(samples, 0, sizeof samples), (held = fread(samples, 2 * channels, SAMPLES, stdin)) > 0) {
            for (c = 0; c < channels; c++) encode(samples + c, channels, &state[c], blocks + c * BYTES);
            fwrite(blocks, BYTES, channels, stdout);
        }
    }
    return 0;
}
